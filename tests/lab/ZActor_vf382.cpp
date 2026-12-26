// Differential test: ZActor_vf382 (0x0046A6E0) against the original code, with a mock vtable for slots 336 and 375.
//
// Both virtual callees (RET 4) are naked EAX pass-through mocks. The real targets can return WITHOUT writing all of EAX (0x00465510 starts with `mov al,[esp+4]`), which hands the
// caller's EAX back; the full 32-bit EAX is compared. In the original:
//   slot 336 vf336(1):  EAX at the call = the vtable pointer (`mov eax,[esi]`)
//   slot 375 vf375(1):  EAX at the call = the result of the vf336 call, and the function ends with that call, so the result of vf375 IS the function's EAX
// Each mock returns its entry EAX unchanged (no write) about a third of the time, writes only AL about a third of the time and writes all of EAX otherwise. The reimplementation only
// agrees if it feeds EAX = vtable pointer to vf336 and EAX = vf336's result to vf375 (naked thunk ZActor_vf382_CallEax1).
#include "lab.h"
#include "../../src/player/ZActor_vf382.cpp"

namespace {
uint32_t __cdecl H(uint32_t slot, void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(slot, self, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M336() {             // __thiscall, one stack argument (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 336
        call H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M375() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 375
        call H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0046A6E0, 27, ZActor_vf382) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = vf375's result
    const Fn original = (Fn)0x0046A6E0;
    lab::MockVT vt;
    vt.set(336, (void*)&M336);
    vt.set(375, (void*)&M375);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf382(self, nullptr); });
    }
}
