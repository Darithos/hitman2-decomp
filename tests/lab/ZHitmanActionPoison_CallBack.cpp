// Differential test: ZHitmanActionPoison_CallBack (0x005225D0, plain RET) against the original code. Two mock objects: the action (this; slot 9 = call [vt+0x24] a NAKED pass-through mock,
// no stack argument; slot 10 = call [vt+0x28], plain mock) and the hitman at this+8 (slot 115 = call [vt+0x1CC], one stack argument, NAKED pass-through). The naked mocks log their entry EAX
// (= the vtable pointer, as the original loads it) and return it unchanged / with only AL written / fully, so the original's EAX bits 8..31 (taken from the last virtual result) can only
// match when ours enters the callee with the same EAX. [this+0x14] is 0 for half of the cases (first-call path), the hitman's byte +0x115F is cleared when AL != 0.
#include "lab.h"
#include "../../src/engine/ZHitmanActionPoison_CallBack.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    return Leak(eaxIn);
}
uint32_t __cdecl H115(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(115, self, a1, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M9() {                   // __thiscall, no stack argument
    __asm {
        push ecx
        push eax
        call H9
        add  esp, 8
        ret
    }
}
__declspec(naked) void M115() {                 // __thiscall, one stack argument (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H115
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005225D0, 61, ZHitmanActionPoison_CallBack) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005225D0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t hitman[0x1200];
    lab::MockVT svt, hvt;
    svt.set(9, (void*)&M9);
    svt.set(10, (void*)&lab::MockU32<10>::fn);
    hvt.set(115, (void*)&M115);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hitman, sizeof hitman);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hitman, sizeof hitman);
        lab::putp(self, 0, svt.slot);
        lab::putp(hitman, 0, hvt.slot);
        lab::putp(self, 0x08, hitman);
        if (c.rng.coin()) lab::put32(self, 0x14, 0);
        else if (c.rng.below(8) == 0) lab::put32(self, 0x14, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionPoison_CallBack(self, nullptr); });
    }
}
