// Differential test: CMenuWindow_OnDeactivate (0x0054C580) against the original code. this's slot 23 (0x5C) is a NAKED mock (two stack arguments popped by the callee) that logs ECX, both
// arguments and its entry EAX (= this's vtable pointer) and returns that EAX unchanged / with only AL replaced / random; the full EAX is compared.
#include "lab.h"
#include "../../src/ui/CMenuWindow_OnDeactivate.cpp"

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
uint32_t __cdecl H2(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(slot, self, a, b, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M23() {          // __thiscall, two stack arguments popped by the callee
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 23
        call H2
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0054C580, 13, CMenuWindow_OnDeactivate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054C580;
    lab::MockVT vt;
    vt.set(23, (void*)&M23);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CMenuWindow_OnDeactivate(self, nullptr); });
    }
}
