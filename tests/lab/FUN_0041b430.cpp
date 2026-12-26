// Differential test: FUN_0041b430 (0x0041B430, __thiscall(blk), RET 4): block check of the memory manager. 0x0041ACA0 (stdcall-like, 1 arg = blk+0x20, RET 4, ignores ECX) is mocked: it logs its
// argument and, half of the time, rewrites the header hash [blk+0x10] (so the hash-changed path is driven). Slot 29 of `this` (two stack args, RET 8) is a NAKED pass-through mock: it logs
// its entry EAX (so a missing preload in the second call shows up) and returns the entry EAX / an AL-patched value / a random value. The guard dword at blk + x + 0x20 holds 0x87654321 half
// of the time (x = [blk+0x18] & 0x1FFFFFFF kept small: 0..0x30, plus the top bits set at random to drive the AND mask). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b430.cpp"

namespace {
uint32_t __stdcall M_aca0(uint32_t arg) {
    lab::rec(0x0041ACA0, nullptr, arg);
    if (lab::ret32() & 1) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(arg - 0x10)), 0, lab::ret32());
    return lab::ret32();                                                       // the real callee writes all of EAX; it reaches the first slot-29 call as its entry EAX
}
uint32_t __cdecl H29(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2) {
    lab::rec(29, self, a1, a2, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M29() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       call H29
                                       add  esp, 16
                                       ret  8 } }
} // namespace

LAB_TEST(0x0041B430, 93, FUN_0041b430) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041B430;
    lab::CallMocks cm;
    cm.mock(0x0041ACA0, (void*)&M_aca0);
    cm.sites({0x0041B443});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(29, (void*)&M29);
    alignas(16) uint8_t self[0x40], blk[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t x = c.rng.below(0x31);
        lab::put32(blk, 0x18, (x & 0x1FFFFFFFu) | (c.rng.u32() & 0xE0000000u));
        if (c.rng.below(2)) lab::put32(blk, 0x20 + x, 0x87654321u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, blk); }, [&] { return h2::impl::FUN_0041b430(self, nullptr, blk); });
    }
}
