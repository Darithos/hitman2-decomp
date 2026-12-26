// Differential test: ZBoid_vf209 (0x004F7AC0) against the original code. x87 (FLD / FADD m64 / FSTP; the scaling by 200.0f runs in the REAL 0x005C1EF0), a 0x70-byte stack record handed to a
// virtual call, raw dword copies, four virtual calls. Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf; the "world" object is stored at engine+0xAD8 (own block, mock vtable).
//  * `this` + 0x12B points at one of two geometry objects (A or B, own mock vtables); geo+8 points at a "position" block whose dwords +0x24/+0x28/+0x2C feed the record (special float
//    patterns incl. signalling NaNs);
//  * world vtable slot 177 (6 stack args): logs (this, 0, 1, -1, 1, 0) and the DEFINED fields of the record by value (Q+0..0x17: position and the scaled direction, +0x34 = 1.0f and +0x44 = 0
//    from 0x005C5CC0, flag byte +0x6C = 0), then writes the hit vector (+0x28/+0x2C/+0x30) and sometimes re-points this+0x12B at the OTHER geometry object (the original re-reads it
//    after the call); returns the full EAX scripted (AL zero about half of the time: the miss path returns this EAX);
//  * geometry slot 29 (1 stack arg = this+0x137, logged as a number); this slot 208 (3 stack args, EAX returned);
//  * 0x005C5CC0 and 0x005C1EF0 run for real in both versions (pure stores / x87).
// Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf209.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_geoA = nullptr;
uint8_t* g_geoB = nullptr;

uint32_t __fastcall M177(void* self, void*, uint8_t* a, uint32_t b, uint32_t cc, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(177, self, b, cc, d, e, f);
    for (int k = 0; k < 6; ++k) lab::g_env.log.push_back(lab::get32(a, k * 4));            // position + scaled direction
    lab::g_env.log.push_back(lab::get32(a, 0x34));
    lab::g_env.log.push_back(lab::get32(a, 0x44));
    lab::g_env.log.push_back(a[0x6C]);
    lab::put32(a, 0x28, lab::specialF32(lab::g_env.ret));
    lab::put32(a, 0x2C, lab::specialF32(lab::g_env.ret));
    lab::put32(a, 0x30, lab::specialF32(lab::g_env.ret));
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0x12B, (lab::get32(g_self, 0x12B) == (uint32_t)(uintptr_t)g_geoA) ? g_geoB : g_geoA);
    const uint32_t q = lab::ret32();
    return (q & 6) ? q | 1u : (q & 0xFFFFFF00u);                                           // AL zero or not, upper bits random
}
} // namespace

LAB_TEST(0x004F7AC0, 212, ZBoid_vf209) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F7AC0;
    lab::MockVT selfVt, worldVt, geoVt;
    selfVt.set(208, (void*)&lab::MockU32<208, uint32_t, uint32_t, uint32_t>::fn);
    worldVt.set(177, (void*)&M177);
    geoVt.set(29, (void*)&lab::MockU32<29, uint32_t>::fn);
    lab::CallMocks cm;                                                                      // nothing mocked: the two direct callees are pure and run for real
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t world[0x40];
    alignas(16) uint8_t geoA[0x40];
    alignas(16) uint8_t geoB[0x40];
    alignas(16) uint8_t posA[0x60];
    alignas(16) uint8_t posB[0x60];
    g_self = self;
    g_geoA = geoA;
    g_geoB = geoB;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(world, sizeof world);
    sc.add(geoA, sizeof geoA);
    sc.add(geoB, sizeof geoB);
    sc.add(posA, sizeof posA);
    sc.add(posB, sizeof posB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, world, sizeof world);
        lab::fill(c.rng, geoA, sizeof geoA);
        lab::fill(c.rng, geoB, sizeof geoB);
        lab::fill(c.rng, posA, sizeof posA);
        lab::fill(c.rng, posB, sizeof posB);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(world, 0, worldVt.slot);
        lab::putp(geoA, 0, geoVt.slot);
        lab::putp(geoB, 0, geoVt.slot);
        lab::putp(geoA, 8, posA);
        lab::putp(geoB, 8, posB);
        lab::putp(self, 0x12B, c.rng.coin() ? geoA : geoB);
        lab::putp(sys.engine, 0xAD8, world);
        for (int k = 0; k < 3; ++k) {
            lab::put32(posA, 0x24 + 4 * k, lab::specialF32(c.rng));
            lab::put32(posB, 0x24 + 4 * k, lab::specialF32(c.rng));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoid_vf209(self, nullptr); });
    }
}
