// Differential test: ZActionMap_GetActionValue_0040A460 (0x0040A460) against the original code. Both direct callees are mocked at their call sites:
//   0x00409B10 (IsActive, thiscall, RET 0) at 0x0040A46A and 0x0040A900 (action group value, thiscall, RET 0) at 0x0040A48A.
// The mocks are NAKED EAX pass-throughs (they preserve EDX like the real callees: the original keeps `action` in EDX across the first call): sometimes they return the EAX they were
// called with, sometimes only AL changes, sometimes a full EAX. The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`; the FULL EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZActionMap_GetActionValue_0040A460.cpp"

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
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    return Leak(eaxIn);
}
__declspec(naked) void MIsActive() {            // __thiscall, no stack argument, RET 0
    __asm {
        push edx
        push eax
        push ecx
        push 0x00409B10
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
__declspec(naked) void MGroup() {
    __asm {
        push edx
        push eax
        push ecx
        push 0x0040A900
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x0040A460, 55, ZActionMap_GetActionValue_0040A460) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0040A460);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00409B10, (void*)&MIsActive);
    cm.mock(0x0040A900, (void*)&MGroup);
    cm.sites({0x0040A46A, 0x0040A48A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t action[0x20];
    alignas(16) uint8_t target[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(action, sizeof action);
    sc.add(target, sizeof target);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, action, sizeof action);
        lab::fill(c.rng, target, sizeof target);
        static const uint32_t kType[4] = {0, 1, 2, 0xFFFFFF00u};
        lab::put32(action, 0, c.rng.below(4) == 3 ? c.rng.u32() : kType[c.rng.below(3)]);
        lab::putp(action, 4, c.rng.below(8) == 0 ? (const void*)(uintptr_t)c.rng.u32() : (const void*)target);   // only dereferenced for type 0
        if (lab::get32(action, 0) != 0) lab::putp(action, 4, (const void*)(uintptr_t)c.rng.u32());
        else lab::putp(action, 4, target);
        void* arg = c.rng.below(8) == 0 ? nullptr : (void*)action;
        uint32_t k = c.rng.u32();
        if (c.rng.below(3) == 0) k &= 0xFFFFFF00u;                    // AL = 0 on entry: the IsActive mock may hand it straight back
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActionMap_GetActionValue_0040A460(self, k, arg); });
    }
}
