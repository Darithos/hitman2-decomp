// Differential test: CLevelControl_PushPopScene (0x005066C0) against the original code, entered through lab::EaxThunk with a random EAX K (the pop path's EAX at the call is
// (K & 0xFFFFFF00) | 0 because of `mov al,[esp+4]`; the reimplementation gets K as `entryEax`). Slots 42 (+0xA8, push) and 43 (+0xAC, pop) of the object's vtable are NAKED mocks, no stack
// argument popped (the original pushes none: RET 0), that log ECX and the ENTRY EAX and, like the real slot-42 target 0x00404C80 (a bare `ret`), sometimes return WITHOUT writing EAX,
// sometimes write only AL, sometimes all of EAX. The full EAX is compared. The flag's low byte is driven zero / non-zero, and the upper flag bytes are random (only AL is tested).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/CLevelControl_PushPopScene.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M42() { __asm { push ecx
                                       push eax
                                       push 42
                                       call H
                                       add  esp, 12
                                       ret } }
__declspec(naked) void M43() { __asm { push ecx
                                       push eax
                                       push 43
                                       call H
                                       add  esp, 12
                                       ret } }
} // namespace

LAB_TEST(0x005066C0, 30, CLevelControl_PushPopScene) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005066C0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(42, (void*)&M42);
    vt.set(43, (void*)&M43);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t flag = c.rng.u32();
        if (c.rng.coin()) flag &= 0xFFFFFF00u;       // AL = 0: the pop path (upper bytes stay random)
        else if ((flag & 0xFFu) == 0) flag |= 1u;     // AL != 0: the push path
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::CLevelControl_PushPopScene(self, k, flag); });
    }
}
