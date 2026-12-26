// Differential test: CInvDetails_CloseItemView (0x005462F0) against the original code. __thiscall, no stack argument (plain RET), EAX compared in full.
// this+0x5B (the "open" dword) is driven zero / non-zero, the owner pointer at this+0x5F null / valid, the child pointer at this+0x63 null / valid. Direct calls mocked: 0x005470E0 (plain RET,
// no stack argument) and 0x00547350 (RET 4, one stack argument = 1; its result is the function's EAX on the long path). The owner has a vtable with slot 142 (no stack argument), the child
// a vtable with slot 127 (one stack argument = 1); both log ECX and the arguments. The field this+0x63 is checked as cleared by the post-state compare.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CInvDetails_CloseItemView.cpp"

LAB_TEST(0x005462F0, 67, CInvDetails_CloseItemView) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005462F0;
    lab::CallMocks cm;
    cm.mock(0x005470E0, (void*)&lab::MockU32<0x005470E0>::fn);
    cm.mock(0x00547350, (void*)&lab::MockU32<0x00547350, uint32_t>::fn);
    cm.sites({0x00546323, 0x0054632C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtOwner, vtChild;
    vtOwner.set(142, (void*)&lab::MockU32<142>::fn);
    vtChild.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t child[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(child, sizeof child);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(owner, 0, vtOwner.slot);
        lab::putp(child, 0, vtChild.slot);
        if (c.rng.below(5) == 0) lab::put32(self, 0x5B, 0);                    // not open
        else lab::put32(self, 0x5B, c.rng.u32() | 1u);
        if (c.rng.below(4) == 0) lab::put32(self, 0x5F, 0); else lab::putp(self, 0x5F, owner);
        if (c.rng.below(3) == 0) lab::put32(self, 0x63, 0); else lab::putp(self, 0x63, child);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CInvDetails_CloseItemView(self, nullptr); });
    }
}
