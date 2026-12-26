// Differential test: CUnderCarriageCar_Init (0x00593B40, __thiscall(group, type, scale), RET 0xC) against the original code. The group object has a mock vtable with slot 33 (the
// `call [eax+0x84]`, two stack arguments, RET 8, result ignored). Direct callees mocked (arity from their RET n): 0x00594260 / 0x00593EC0 (plain RET), 0x00593BE0 / 0x00593C90 / 0x00593D40
// (one stack argument, RET 4). `type` takes 0..3 (all four jump-table cases; 2 and 3 reach the same callee through different sites) and values above 3 (4, 0xFFFFFFFF, random: the unsigned
// `ja`). Global g_pSysInterface (0x006A8C64) points into the SAME arena as `this` so that the alias path (this+0x48 == sys+0x38: no copy) is driven. EAX = sys + 0x38 in full;
// post-state: the arena (this fields 0x30 / 0x38 / 0x48 / 0x84).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CUnderCarriageCar_Init.cpp"

LAB_TEST(0x00593B40, 142, CUnderCarriageCar_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00593B40;
    lab::CallMocks cm;
    cm.mock(0x00594260, (void*)&lab::MockU32<0x00594260>::fn);
    cm.mock(0x00593BE0, (void*)&lab::MockU32<0x00593BE0, uint32_t>::fn);
    cm.mock(0x00593C90, (void*)&lab::MockU32<0x00593C90, uint32_t>::fn);
    cm.mock(0x00593D40, (void*)&lab::MockU32<0x00593D40, uint32_t>::fn);
    cm.mock(0x00593EC0, (void*)&lab::MockU32<0x00593EC0>::fn);
    cm.sites({0x00593B64, 0x00593B80, 0x00593B8E, 0x00593B9C, 0x00593BAA, 0x00593BB1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(33, (void*)&lab::MockU32<33, void*, void*>::fn);        // ZGROUP::GetRootTM(out, this): result ignored by the caller
    alignas(16) uint8_t arena[0x2400];
    alignas(16) uint8_t grp[0x40];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(grp, sizeof grp);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, grp, sizeof grp);
        lab::putp(grp, 0, vt.slot);
        const bool alias = c.rng.below(4) == 0;
        const size_t sysOff = alias ? 0x1800 : 0x2000;
        const size_t selfOff = alias ? sysOff + 0x38 - 0x48 : 0x100;   // alias: this+0x48 == sys+0x38
        uint8_t* const self = arena + selfOff;
        sc.globalPtr(0x006A8C64, arena + sysOff, 0);                    // inside the arena region already
        uint32_t type;
        switch (c.rng.below(8)) {
            case 0: case 1: case 2: case 3: type = c.rng.below(4); break;
            case 4: type = 4; break;
            case 5: type = 0xFFFFFFFFu; break;
            case 6: type = 0x80000000u; break;
            default: type = c.rng.u32(); break;
        }
        const uint32_t scale = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, grp, type, scale); }, [&] { return h2::impl::CUnderCarriageCar_Init(self, nullptr, grp, type, scale); });
    }
}
