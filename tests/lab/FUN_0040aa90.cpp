// Differential test: FUN_0040aa90 (0x0040AA90) against the original code. 0x0040AD80 (__thiscall, no argument) and 0x004029D0 (__cdecl, one argument) are NAKED EAX pass-through mocks: each logs its
// ECX / argument AND the EAX it was entered with (the original has the caller's EAX / the previous result there), then returns that EAX unchanged, with only AL replaced, or a random EAX.
// The original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`): a missing EAX preload in the reimplementation changes the log. this->8 is null about a third of
// the time (return = the first callee's EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040aa90.cpp"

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
uint32_t __cdecl MThis_H(void* self, uint32_t eaxIn) { return EaxMockBody(0x0040AD80, self, eaxIn); }
__declspec(naked) void MThis() { __asm push eax __asm push ecx __asm call MThis_H __asm add esp, 8 __asm ret }
uint32_t __cdecl MDel_H(uint32_t eaxIn, void* p) { return EaxMockBody(0x004029D0, p, eaxIn); }
__declspec(naked) void MDel() { __asm push dword ptr [esp + 4] __asm push eax __asm call MDel_H __asm add esp, 8 __asm ret }
}

LAB_TEST(0x0040AA90, 26, FUN_0040aa90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040AA90);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0040AD80, (void*)&MThis);
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x0040AA93, 0x0040AAA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], blk[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0); else lab::putp(self, 8, blk);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040aa90(self, k); });
    }
}
