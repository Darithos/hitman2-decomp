// Differential test: FUN_0054d5f0 (0x0054D5F0, __thiscall, no argument, plain RET) against the original code. Two kinds of EAX: the flag path writes only AL (`mov al,[ecx+0xC5]`), so the original
// is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`); the other path calls the object's slot 23 (`call [eax+0x5C]`, two stack arguments 0x110 and 0, RET 8), a naked
// mock that logs ECX, both arguments and its ENTRY EAX and returns a random value, its entry EAX unchanged, or only AL replaced (the reimplementation must preload EAX like the original).
// The byte at +0xC5 is zero about half of the time. EAX compared in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0054d5f0.cpp"

namespace {
uint32_t __cdecl HSlot23(void* ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    lab::rec(23, ecxv, a0, a1);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot23() {         // __thiscall(ecx, 2 stack args), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HSlot23
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0054D5F0, 23, FUN_0054d5f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0054D5F0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(23, (void*)&MSlot23);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.coin()) self[0xC5] = 0;
        else if (self[0xC5] == 0) self[0xC5] = (uint8_t)(1 + c.rng.below(255));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0054d5f0(self, k); });
    }
}
