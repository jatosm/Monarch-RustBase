#include "cache.h"
#include "world.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <thread>

#include "memory.h"
#include "offsets.h"
#include "resources.h"

namespace
{
    std::mutex publish_mtx;
    std::shared_ptr<const cache::snapshot> published{ std::make_shared<cache::snapshot>() };

    std::atomic<bool> running{ false };
    std::thread worker;

    constexpr std::size_t max_entities = 4096;
    constexpr int tick_ms = 50;

    void publish(std::shared_ptr<cache::snapshot> snap)
    {
        std::lock_guard lock(publish_mtx);
        published = std::move(snap);
    }

    bool resolve_entity_list(std::uint64_t statics, std::uint64_t& buffer, std::int32_t& count)
    {
        static constexpr std::uint64_t wrappers[] = { 0x18, 0x28, 0x30, 0x10, 0x38 };
        static constexpr std::uint64_t hops[]     = { 0x18, 0x10, 0x20, 0x28 };
        static constexpr std::uint64_t vals[]     = { 0x20, 0x18, 0x10 };

        for (const std::uint64_t wf : wrappers)
        {
            const std::uint64_t w = mem.read<std::uint64_t>(statics + wf);
            if (!valid_addr(w))
                continue;

            const std::uint64_t realm = rust::decrypt_wrapper(w, rust::unscramble_client_entities);
            if (!valid_addr(realm))
                continue;

            for (const std::uint64_t hop : hops)
            {
                const std::uint64_t h = mem.read<std::uint64_t>(realm + hop);
                if (!valid_addr(h))
                    continue;

                const std::uint64_t list = rust::decrypt_wrapper(h, rust::unscramble_entity_list);
                if (!valid_addr(list))
                    continue;

                for (const std::uint64_t vf : vals)
                {
                    const std::uint64_t container = mem.read<std::uint64_t>(list + vf);
                    if (!valid_addr(container))
                        continue;

                    const std::uint64_t arr = mem.read<std::uint64_t>(container + off::net::buffer);
                    const std::int32_t n = mem.read<std::int32_t>(container + off::net::count);
                    if (!valid_addr(arr) || n <= 0 || n > 20000)
                        continue;

                    const std::uint64_t first = mem.read<std::uint64_t>(arr);
                    if (!valid_addr(first))
                        continue;

                    const std::uint64_t klass = mem.read<std::uint64_t>(first);
                    if (rust::class_name_of(klass).empty())
                        continue;

                    buffer = arr;
                    count = n;
                    return true;
                }
            }
        }

        return false;
    }

    bool is_player_class(std::uint64_t klass)
    {
        const std::string name = rust::class_name_of(klass);
        if (name.empty())
            return false;

        return name.find("Player") != std::string::npos
            || name.find("NPC") != std::string::npos;
    }

    std::uint64_t g_pos_offset = 0;

    rust::vector3 read_position(std::uint64_t model, const rust::vector3* eye = nullptr)
    {
        if (!valid_addr(model))
            return {};

        if (g_pos_offset)
        {
            const rust::vector3 v = mem.read<rust::vector3>(model + g_pos_offset);
            return v.sane() ? v : rust::vector3{};
        }

        for (const std::uint64_t candidate : off::pmodel::position_candidates)
        {
            const rust::vector3 v = mem.read<rust::vector3>(model + candidate);
            if (!v.sane())
                continue;

            if (eye)
            {
                const float dx = v.x - eye->x;
                const float dz = v.z - eye->z;
                const float dy = eye->y - v.y;
                const float xz = std::sqrt(dx * dx + dz * dz);

                if (xz < 2.0f && dy > 1.2f && dy < 2.2f)
                {
                    g_pos_offset = candidate;
                    return v;
                }
                continue;
            }

            return v;
        }

        return {};
    }

    rust::vector3 bone_pos(std::uint64_t model, int index)
    {
        if (!valid_addr(model))
            return {};

        const std::uint64_t arr = mem.read<std::uint64_t>(model + off::model::bone_transforms);
        if (!valid_addr(arr))
            return {};

        const std::int32_t count = mem.read<std::int32_t>(arr + off::model::bone_arr_count);
        if (index < 0 || index >= count || count > 512)
            return {};

        const std::uint64_t data = mem.read<std::uint64_t>(arr + off::model::bone_arr_data);
        if (!valid_addr(data))
            return {};

        const std::uint64_t xform = mem.read<std::uint64_t>(data + (std::uint64_t)index * 8);
        if (!valid_addr(xform))
            return {};

        const rust::vector3 p = mem.read<rust::vector3>(xform + 0x90);
        return p.sane() ? p : rust::vector3{};
    }

    bool plausible_world_pos(const rust::vector3& v)
    {
        if (!v.sane()) return false;
        if (std::fabs(v.x) > 6000.0f || std::fabs(v.z) > 6000.0f) return false;
        if (v.y < -300.0f || v.y > 800.0f) return false;
        return std::fabs(v.x) + std::fabs(v.z) > 20.0f;
    }

    std::uint64_t g_model_offset_ore = 0;
    std::uint64_t g_model_offset_collectible = 0;

    std::uint64_t& model_slot(int kind)
    {
        return kind == 1 ? g_model_offset_ore : g_model_offset_collectible;
    }

    std::uint64_t find_model(std::uint64_t entity, int kind)
    {
        std::uint64_t& slot = model_slot(kind);
        if (slot)
        {
            const std::uint64_t cached = mem.read<std::uint64_t>(entity + slot);
            return valid_addr(cached) ? cached : 0;
        }

        for (std::uint64_t candidate = 0x08; candidate < 0x600; candidate += 8)
        {
            const std::uint64_t model = mem.read<std::uint64_t>(entity + candidate);
            if (!valid_addr(model))
                continue;

            const std::uint64_t arr = mem.read<std::uint64_t>(model + off::model::bone_transforms);
            if (!valid_addr(arr))
                continue;

            const std::int32_t count = mem.read<std::int32_t>(arr + off::model::bone_arr_count);
            if (count <= 0 || count > 512)
                continue;

            const std::uint64_t data = mem.read<std::uint64_t>(arr + off::model::bone_arr_data);
            if (!valid_addr(data))
                continue;

            const std::uint64_t first = mem.read<std::uint64_t>(data);
            if (!valid_addr(first))
                continue;

            if (!mem.read<rust::vector3>(first + 0x90).sane())
                continue;

            slot = candidate;
            return model;
        }

        return 0;
    }

    rust::vector3 world_position(std::uint64_t entity, int kind)
    {

        const std::uint64_t handle = mem.read<std::uint64_t>(entity + 0x88);
        if (valid_addr(handle))
        {
            const std::uint64_t transform = mem.read<std::uint64_t>(handle);
            if (valid_addr(transform))
            {
                const rust::vector3 v = mem.read<rust::vector3>(transform + 0x90);
                if (plausible_world_pos(v))
                    return v;
            }
        }

        const rust::vector3 lerp = mem.read<rust::vector3>(entity + off::entity::position_lerp);
        if (plausible_world_pos(lerp))
            return lerp;

        const std::uint64_t model = find_model(entity, kind);
        if (model)
        {
            const rust::vector3 v = bone_pos(model, 0);
            if (v.sane())
                return v;
        }

        return {};
    }
    std::string read_string(std::uint64_t str)
    {
        if (!valid_addr(str))
            return {};
        const std::int32_t len = mem.read<std::int32_t>(str + 0x10);
        if (len <= 0 || len > 128)
            return {};
        std::string out;
        out.reserve((std::size_t)len);
        for (std::int32_t i = 0; i < len; ++i)
        {
            const std::uint16_t ch = mem.read<std::uint16_t>(str + 0x14 + (std::uint64_t)i * 2);
            if (!ch)
                break;
            out.push_back(ch < 0x80 ? (char)ch : '?');
        }
        return out;
    }

    std::string collectible_item(std::uint64_t entity)
    {
        const std::uint64_t list = mem.read<std::uint64_t>(entity + 0x210);
        if (!valid_addr(list))
            return {};
        const std::uint64_t first = mem.read<std::uint64_t>(list + 0x20);
        if (!valid_addr(first))
            return {};
        const std::uint64_t def = mem.read<std::uint64_t>(first + 0x10);
        if (!valid_addr(def))
            return {};
        return read_string(mem.read<std::uint64_t>(def + 0x28));
    }

    cache::entity build_entity(std::uint64_t address, std::uint64_t local)
    {
        cache::entity e;
        e.address = address;
        e.is_local = (address == local);

        const std::uint64_t name_ptr = mem.read<std::uint64_t>(address + off::player::display_name);
        e.name = rust::read_unity_string(name_ptr);

        e.flags = mem.read<std::uint64_t>(address + off::player::flags);
        e.sleeping = (e.flags & off::player_flags::sleeping) != 0;
        e.wounded  = (e.flags & off::player_flags::wounded) != 0;

        e.health = mem.read<float>(address + off::combat::health);
        e.max_health = mem.read<float>(address + off::combat::max_health);
        e.dead = mem.read<std::uint32_t>(address + off::combat::lifestate) != 0;

        e.model = mem.read<std::uint64_t>(address + off::player::model);

        e.head = bone_pos(e.model, off::bone::head);
        e.pelvis = bone_pos(e.model, off::bone::pelvis);

        rust::vector3 eye{};
        const bool have_eye = cache::read_eye(eye);

        e.position = read_position(e.model, have_eye ? &eye : nullptr);
        if (!e.position.sane() && e.pelvis.sane())
            e.position = e.pelvis;

        e.has_position = e.position.sane();

        return e;
    }

    void tick()
    {
        auto snap = std::make_shared<cache::snapshot>();
        snap->sequence = cache::get()->sequence + 1;
        snap->build = std::string(off::build);

        if (!mem.attached())
        {
            if (!mem.attach(off::process_name))
            {
                snap->status = "waiting for RustClient.exe";
                publish(std::move(snap));
                return;
            }
        }

        if (!mem.attached() || !mem.base())
        {
            mem.detach();
            snap->status = "attached, GameAssembly.dll not found (EAC protected?)";
            publish(std::move(snap));
            return;
        }

        snap->game_assembly = mem.base();

        const std::uint64_t statics = rust::statics(snap->game_assembly, off::klass::BaseNetworkable);
        if (!statics)
        {
            snap->status = "GameAssembly up, statics not ready (menu or loading?)";
            publish(std::move(snap));
            return;
        }

        std::uint64_t buffer = 0;
        std::int32_t count = 0;
        if (!resolve_entity_list(statics, buffer, count))
        {
            snap->status = "statics up, entity list not resolved";
            publish(std::move(snap));
            return;
        }

        {
            const std::uint64_t cam_statics = rust::statics(snap->game_assembly, off::klass::MainCamera);
            if (cam_statics)
            {
                const std::uint64_t managed = mem.read<std::uint64_t>(cam_statics + off::camera::camera_object);
                const std::uint64_t native = mem.read<std::uint64_t>(managed + off::camera::native_peer);
                if (valid_addr(native))
                {
                    snap->camera = native;
                    snap->has_view = mem.read_raw(native + off::camera::view_projection,
                                                  snap->view, sizeof(snap->view));
                }
            }
        }

        const std::uint64_t lp_statics = rust::statics(snap->game_assembly, off::klass::LocalPlayer);
        if (lp_statics)
        {
            const std::uint64_t wrapper = mem.read<std::uint64_t>(lp_statics + 0x8);
            snap->local = rust::decrypt_wrapper(wrapper, rust::unscramble_client_entities);
        }

        const std::size_t total = static_cast<std::size_t>(std::min<std::int32_t>(count, static_cast<std::int32_t>(max_entities)));

        snap->players.reserve(64);
        snap->scanned = total;

        snap->ores.reserve(256);

        for (std::size_t i = 0; i < total; ++i)

        {
            const std::uint64_t address = mem.read<std::uint64_t>(buffer + i * 8);
            if (!valid_addr(address))
                continue;

            const std::uint64_t klass = mem.read<std::uint64_t>(address);
            const std::string cls = rust::class_name_of(klass);

            if (cls.find("OreResource") != std::string::npos
                || cls.find("Collectible") != std::string::npos)
            {
                cache::entity ore;
                ore.address = address;

                if (cls.find("Collectible") != std::string::npos)
                {
                    const std::string item = collectible_item(address);
                    ore.kind = (int)resources::classify_item(item.c_str());
                }
                else
                {
                    const std::uint32_t ore_hash = mem.read<std::uint32_t>(address + 0x58);
                    ore.kind = (int)resources::classify_ore_hash(ore_hash);
                }

                ore.position = world_position(address, ore.kind);
                ore.has_position = ore.position.sane();

                snap->ores.push_back(std::move(ore));
                continue;
            }

            if (!is_player_class(klass))
                continue;

            ++snap->matched;
            snap->players.push_back(build_entity(address, snap->local));
        }

        if (snap->players.empty())
        {
            snap->status = "chain resolved, no players in the list";
            publish(std::move(snap));
            return;
        }

        const auto local_it = std::find_if(snap->players.begin(), snap->players.end(),
                                           [](const cache::entity& e) { return e.is_local; });

        if (local_it != snap->players.end())
        {
            snap->local_entity = *local_it;

            for (cache::entity& e : snap->players)
            {
                if (e.is_local || !e.has_position || !snap->local_entity.has_position)
                    continue;

                const float dx = e.position.x - snap->local_entity.position.x;
                const float dy = e.position.y - snap->local_entity.position.y;
                const float dz = e.position.z - snap->local_entity.position.z;
                e.distance = std::sqrt(dx * dx + dy * dy + dz * dz);
            }

            std::stable_sort(snap->players.begin(), snap->players.end(),
                             [](const cache::entity& a, const cache::entity& b)
                             {
                                 if (a.is_local != b.is_local)
                                     return a.is_local;
                                 return a.distance < b.distance;
                             });
        }

        {
            static int dbg = 0;
            if (++dbg % 20 == 1)
            {
                int positioned = 0;
                float nearest = 1.0e9f;
                const rust::vector3 lp = snap->local_entity.has_position ? snap->local_entity.position : rust::vector3{};
                for (const auto& o : snap->ores)
                {
                    if (!o.has_position) continue;
                    ++positioned;
                    const float dx = o.position.x - lp.x, dy = o.position.y - lp.y, dz = o.position.z - lp.z;
                    const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
                    if (d < nearest) nearest = d;
                }
            }
        }

        {
            static struct { std::uint64_t addr; rust::vector3 pos; std::uint64_t ms; } hist[64] = {};
            const std::uint64_t now = GetTickCount64();

            for (cache::entity& e : snap->players)
            {
                if (!e.has_position)
                    continue;

                int slot = -1;
                for (int i = 0; i < 64; ++i)
                    if (hist[i].addr == e.address) { slot = i; break; }
                for (int i = 0; i < 64 && slot < 0; ++i)
                    if (!hist[i].addr) { slot = i; break; }
                if (slot < 0)
                    continue;

                if (hist[slot].addr == e.address && hist[slot].ms && now > hist[slot].ms)
                {
                    const float dt = (float)(now - hist[slot].ms) / 1000.0f;
                    if (dt > 0.001f)
                    {
                        e.velocity.x = (e.position.x - hist[slot].pos.x) / dt;
                        e.velocity.y = (e.position.y - hist[slot].pos.y) / dt;
                        e.velocity.z = (e.position.z - hist[slot].pos.z) / dt;
                    }
                }

                hist[slot].addr = e.address;
                hist[slot].pos = e.position;
                hist[slot].ms = now;
            }
        }

        snap->ready = true;
        snap->status = "ok";
        publish(std::move(snap));
    }

    void run()
    {
        while (running.load(std::memory_order_relaxed))
        {
            tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(tick_ms));
        }

        mem.detach();
    }
}

namespace cache
{
    std::atomic<int> ore_visible{ 0 };
    std::shared_ptr<const snapshot> get()
    {
        std::lock_guard lock(publish_mtx);
        return published;
    }

    bool capture_ui_foreground()
    {
        const HWND foreground = GetForegroundWindow();
        if (!foreground)
            return false;

        DWORD pid = 0;
        GetWindowThreadProcessId(foreground, &pid);
        if (!pid)
            return false;

        HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!proc)
            return false;

        wchar_t path[MAX_PATH]{};
        DWORD size = MAX_PATH;
        const bool ok = QueryFullProcessImageNameW(proc, 0, path, &size) != 0;
        CloseHandle(proc);

        if (!ok)
            return false;

        std::wstring exe(path);
        const std::size_t cut = exe.find_last_of(L"\\/");
        if (cut != std::wstring::npos)
            exe.erase(0, cut + 1);

        for (wchar_t& c : exe)
            if (c >= L'A' && c <= L'Z')
                c = static_cast<wchar_t>(c - L'A' + L'a');

        return exe == L"snippingtool.exe"
            || exe == L"screensketch.exe"
            || exe == L"screenclippinghost.exe"
            || exe == L"gamebar.exe";
    }

    bool read_eye(rust::vector3& eye)
    {
        if (!mem.attached() || !mem.base())
            return false;

        const std::uint64_t cam_statics = rust::statics(mem.base(), off::klass::MainCamera);
        if (!cam_statics)
            return false;

        const std::uint64_t managed = mem.read<std::uint64_t>(cam_statics + off::camera::camera_object);
        if (!valid_addr(managed))
            return false;

        const std::uint64_t native = mem.read<std::uint64_t>(managed + off::camera::native_peer);
        if (!valid_addr(native))
            return false;

        eye = mem.read<rust::vector3>(native + off::camera::position);
        return eye.sane();
    }

    bool read_view(float (&view)[16], float aspect)
    {
        (void)aspect;

        if (!mem.attached() || !mem.base())
            return false;

        const std::uint64_t cam_statics = rust::statics(mem.base(), off::klass::MainCamera);
        if (!cam_statics)
            return false;

        const std::uint64_t managed = mem.read<std::uint64_t>(cam_statics + off::camera::camera_object);
        if (!valid_addr(managed))
            return false;

        const std::uint64_t native = mem.read<std::uint64_t>(managed + off::camera::native_peer);
        if (!valid_addr(native))
            return false;

        if (!mem.read_raw(native + off::camera::view_projection, view, sizeof(view)))
            return false;

        const float persp = std::sqrt(view[3] * view[3] + view[7] * view[7] + view[11] * view[11]);
        if (!(persp > 0.5f && persp < 2.0f))
            return false;

        const float trans = std::fabs(view[12]) + std::fabs(view[13]) + std::fabs(view[14]);
        return trans > 1.0f;
    }

    bool game_focused()
    {        const std::uint32_t game_pid = mem.pid();
        if (!game_pid)
            return false;

        const HWND foreground = GetForegroundWindow();
        if (!foreground)
            return false;

        DWORD foreground_pid = 0;
        GetWindowThreadProcessId(foreground, &foreground_pid);

        if (foreground_pid == game_pid || foreground_pid == GetCurrentProcessId())
            return true;

        return capture_ui_foreground();
    }

    void start()
    {
        if (running.exchange(true))
            return;

        worker = std::thread(run);
    }

    void stop()
    {
        if (!running.exchange(false))
            return;

        if (worker.joinable())
            worker.join();
    }
}






