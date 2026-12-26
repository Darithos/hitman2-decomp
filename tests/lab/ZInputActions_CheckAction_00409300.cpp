// Differential test: ZInputActions_CheckAction_00409300 (0x00409300) against the original code. The direct callees 0x00409B10 (IsActive, thiscall RET 0, at 0x00409307) and 0x0040A870
// (CheckGroup, thiscall RET 0, at 0x00409316) are NAKED EAX pass-through mocks. The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`;
// the FULL EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZInputActions_CheckAction_00409300.cpp"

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
        push 0x0040A870
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00409300, 31, ZInputActions_CheckAction_00409300) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    lab::EaxThunk th(0x00409300);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00409B10, (void*)&MIsActive);
    cm.mock(0x0040A870, (void*)&MGroup);
    cm.sites({0x00409307, 0x00409316});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t action[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(action, sizeof action);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, action, sizeof action);
        uint32_t k = c.rng.u32();
        if (c.rng.below(3) == 0) k &= 0xFFFFFF00u;
        th.set(k);
        void* unused = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, action, unused); }, [&] { return h2::impl::ZInputActions_CheckAction_00409300(self, k, action, unused); });
    }
}
