// Differential test: ZEngineDataBase_PopValues (0x00422F80) against the original code.
//   * Global fixtures: 0x006A8C64 (g_pSysInterface: a block INSIDE a 0x4000-byte arena at +0x1400 so that the NewScene record a1 can overlap it: a1 = sys-0x10F4 makes sys+0x38 == a1+0x112C and
//     sys+0x3C == a1+0x1130, a1 = sys-0x110C makes sys+0x28 == a1+0x1134), 0x006A8C7C (pointer, null case driven), 0x006A8C60 (pointer, never null: the original does not test it).
//   * Direct calls mocked: 0x00420070, 0x00422E20 (thiscall, no args), 0x004DFA10 (cdecl alloc: null or a pool object), 0x005AF5A0 (returns ANOTHER pool object than the allocated one).
//   * Virtual slots: sys (3, 4, 59), sys+0x189C / sys+0x18A0 / 0x006A8C7C objects (6, null cases driven), 0x006A8C60 object (39), sys+0x170C object (30, null case) and a1[0x110].vf0(1).
//   * EAX = the dword a1+0x1138, compared in full. The unaligned dword RMW at this+0x5D0F, the unaligned 0x402-dword copy to this+0xC37 and the other stores are compared as memory.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_PopValues.cpp"

namespace {
uint8_t* g_pool[4] = {};
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_pool[r % 4];
}
uint32_t __fastcall M5AF5A0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x5AF5A0u, self, a, b); return (uint32_t)(uintptr_t)g_pool[lab::ret32() % 4]; }
} // namespace

LAB_TEST(0x00422F80, 532, ZEngineDataBase_PopValues) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00422F80;
    lab::CallMocks cm;
    cm.mock(0x00420070, (void*)&lab::MockU32<0x00420070>::fn);
    cm.mock(0x00422E20, (void*)&lab::MockU32<0x00422E20>::fn);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005AF5A0, (void*)&M5AF5A0);
    cm.sites({0x00422FAE, 0x00422FF9, 0x0042306D, 0x0042308B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, vt6, g2vt, o170vt, pvt;
    svt.set(3, (void*)&lab::MockU32<3>::fn);
    svt.set(4, (void*)&lab::MockU32<4>::fn);
    svt.set(59, (void*)&lab::MockU32<59>::fn);
    vt6.set(6, (void*)&lab::MockU32<6>::fn);
    g2vt.set(39, (void*)&lab::MockU32<39>::fn);
    o170vt.set(30, (void*)&lab::MockU32<30, uint32_t>::fn);
    pvt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) static uint8_t self[0x5E00], scn[0x1180], arena[0x4000];
    alignas(16) static uint8_t o189c[0x40], o18a0[0x40], o7c[0x40], oG2[0x40], o170[0x40], pool[4][0x40];
    for (int k = 0; k < 4; ++k) g_pool[k] = pool[k];
    uint8_t* const sysp = arena + 0x1400;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scn, sizeof scn);
    sc.add(arena, sizeof arena);
    sc.add(o189c, sizeof o189c);
    sc.add(o18a0, sizeof o18a0);
    sc.add(o170, sizeof o170);
    for (int k = 0; k < 4; ++k) sc.add(pool[k], sizeof pool[k]);
    sc.globalPtr(0x006A8C64, sysp, 0);
    sc.globalPtr(0x006A8C7C, o7c, sizeof o7c);
    sc.globalPtr(0x006A8C60, oG2, sizeof oG2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scn, sizeof scn);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, o189c, sizeof o189c);
        lab::fill(c.rng, o18a0, sizeof o18a0);
        lab::fill(c.rng, o7c, sizeof o7c);
        lab::fill(c.rng, oG2, sizeof oG2);
        lab::fill(c.rng, o170, sizeof o170);
        for (int k = 0; k < 4; ++k) { lab::fill(c.rng, pool[k], sizeof pool[k]); lab::putp(pool[k], 0, pvt.slot); }
        lab::putp(sysp, 0, svt.slot);
        lab::putp(o189c, 0, vt6.slot);
        lab::putp(o18a0, 0, vt6.slot);
        lab::putp(o7c, 0, vt6.slot);
        lab::putp(oG2, 0, g2vt.slot);
        lab::putp(o170, 0, o170vt.slot);
        lab::putp(sysp, 0x189C, c.rng.below(4) == 0 ? nullptr : (void*)o189c);
        lab::putp(sysp, 0x18A0, c.rng.below(4) == 0 ? nullptr : (void*)o18a0);
        lab::putp(sysp, 0x170C, c.rng.below(3) == 0 ? nullptr : (void*)o170);
        sc.globalPtr(0x006A8C7C, c.rng.below(4) == 0 ? nullptr : (void*)o7c, 0);
        uint8_t* a1 = scn;
        switch (c.rng.below(8)) {
            case 0: a1 = sysp - 0x10F4; break;
            case 1: a1 = sysp - 0x110C; break;
            default: break;
        }
        // a1[0x110]: null or a pool object; a1[0x80]: zero or not
        lab::putp(a1, 0x110, c.rng.below(3) == 0 ? nullptr : (void*)pool[c.rng.below(4)]);
        if (c.rng.below(3) == 0) lab::put32(a1, 0x80, 0);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, a1); }, [&] { return h2::impl::ZEngineDataBase_PopValues(self, nullptr, a1); });
    }
}
