// Differential test: FUN_0040b070 (0x0040B070) against the original code. 0x0040B180 and 0x0040B0A0 (__thiscall, no argument) and 0x004029D0 (__cdecl, one argument) are NAKED EAX pass-through mocks:
// each logs its ECX / argument AND the EAX it was entered with (the chain entry EAX -> r1 -> r2 of the original), then returns that EAX unchanged, with only AL replaced, or a random EAX.
// The original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`). this->0x42 bit 1 and this->0xC (null / non-null) are driven so the delete is reached, skipped on
// the flag, and skipped on null; the vtable store (this->0 = 0x0063B834) is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040b070.cpp"

namespace {
uint32_t EaxMockBody(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl MA_H(void* self, uint32_t eaxIn) { return EaxMockBody(0x0040B180, self, eaxIn); }
__declspec(naked) void MA() { __asm push eax __asm push ecx __asm call MA_H __asm add esp, 8 __asm ret }
uint32_t __cdecl MB_H(void* self, uint32_t eaxIn) { return EaxMockBody(0x0040B0A0, self, eaxIn); }
__declspec(naked) void MB() { __asm push eax __asm push ecx __asm call MB_H __asm add esp, 8 __asm ret }
uint32_t __cdecl MDel_H(uint32_t eaxIn, void* p) { return EaxMockBody(0x004029D0, p, eaxIn); }
__declspec(naked) void MDel() { __asm push dword ptr [esp + 4] __asm push eax __asm call MDel_H __asm add esp, 8 __asm ret }
}

LAB_TEST(0x0040B070, 45, FUN_0040b070) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040B070);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0040B180, (void*)&MA);
    cm.mock(0x0040B0A0, (void*)&MB);
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x0040B079, 0x0040B080, 0x0040B093});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], blk[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        if (c.rng.below(4) == 0) lab::put32(self, 0xC, 0); else lab::putp(self, 0xC, blk);
        if (c.rng.below(3) == 0) self[0x42] &= ~2; else self[0x42] |= 2;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040b070(self, k); });
    }
}
