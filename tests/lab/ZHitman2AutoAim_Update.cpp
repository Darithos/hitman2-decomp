// Differential test: ZHitman2AutoAim_Update (0x00528430, thiscall, no argument, plain RET; C++ with a loop over a pointer array the callee fills). Mocks: slot 6 of the list object at [[g+0x170C]+0xB1] (one
// pointer argument = the array in the caller's frame: writes n pointers (0..6) to actor blocks and returns n), the actors' objects (at [actor+0x54]) with slots 115 (bool AL, a constant-dependent mock: the
// three queried class ids get independent random answers) / 337 / 424, 0x00528520 (thiscall RET 8: (object, out vector): writes three scripted floats, bool AL), 0x00528680 (RET 4: reads the vector, logs
// its bytes, bool AL), 0x005286D0 (RET 8: logs the actor and the vector bytes). Vectors are stack locals: only values are logged. [this+8] is zero one time in five. The full EAX is compared (0 or n).
// Global fixture: g_pSysInterface (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHitman2AutoAim_Update.cpp"

namespace {
alignas(16) uint8_t g_actor_528430[6][0x80];
alignas(16) uint8_t g_obj_528430[6][0x40];
uint32_t __fastcall M6(void* self, void*, uint32_t* out) {
    lab::rec(6, self);
    const uint32_t n = lab::ret32() % 7;
    for (uint32_t i = 0; i < n; ++i) out[i] = (uint32_t)(uintptr_t)g_actor_528430[lab::ret32() % 6];
    lab::g_env.log.push_back(n);
    return n;
}
uint32_t __fastcall M115(void* self, void*, uint32_t a1) { lab::rec(115, self, a1); return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u); }
uint32_t __fastcall M5_28520(void* self, void*, uint32_t o, uint32_t* vec) {
    lab::rec(0x00528520, self, o);
    for (int i = 0; i < 3; ++i) { vec[i] = lab::ret32(); lab::g_env.log.push_back(vec[i]); }
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u);
}
uint32_t __fastcall M5_28680(void* self, void*, const uint32_t* vec) {
    lab::rec(0x00528680, self, vec[0], vec[1], vec[2]);
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u);
}
uint32_t __fastcall M5_286D0(void* self, void*, uint32_t actor, const uint32_t* vec) {
    lab::rec(0x005286D0, self, actor, vec[0], vec[1], vec[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00528430, 233, ZHitman2AutoAim_Update) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00528430;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blk170c[0x140];
    alignas(16) uint8_t listobj[0x40];
    lab::MockVT listvt, objvt;
    listvt.set(6, (void*)&M6);
    objvt.set(115, (void*)&M115);
    objvt.set(337, (void*)&lab::MockZ<337>::fn);
    objvt.set(424, (void*)&lab::MockBool<424>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk170c, sizeof blk170c);
    sc.add(listobj, sizeof listobj);
    for (auto& a : g_actor_528430) sc.add(a, sizeof a);
    for (auto& o : g_obj_528430) sc.add(o, sizeof o);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00528520, (void*)&M5_28520);
    cm.mock(0x00528680, (void*)&M5_28680);
    cm.mock(0x005286D0, (void*)&M5_286D0);
    cm.sites({0x005284DC, 0x005284EC, 0x005284FD});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk170c, sizeof blk170c);
        lab::fill(c.rng, listobj, sizeof listobj);
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, g_actor_528430[k], sizeof g_actor_528430[k]);
            lab::fill(c.rng, g_obj_528430[k], sizeof g_obj_528430[k]);
            lab::putp(g_obj_528430[k], 0, objvt.slot);
            lab::putp(g_actor_528430[k], 0x54, g_obj_528430[k]);
        }
        lab::putp(listobj, 0, listvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, blk170c);
        lab::putp(blk170c, 0xB1, listobj);
        if (c.rng.below(5) == 0) lab::put32(self, 8, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitman2AutoAim_Update(self, nullptr); });
    }
}
