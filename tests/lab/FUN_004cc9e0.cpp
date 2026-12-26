// Differential test: FUN_004cc9e0 (0x004CC9E0): `mov eax,[ecx] ; call [eax] ; ret 4`. Slot 0 of this is a NAKED mock (plain RET, no stack argument, like the real slot target 0x004CCAA0) that logs
// ECX and the entry EAX (= the vtable pointer) and, like real callees, sometimes returns without writing EAX, sometimes writes only AL, sometimes all of EAX. The full EAX is compared;
// the caller's stack argument is random (it must not reach the callee).
#include "lab.h"
#include "../../src/engine/FUN_004cc9e0.cpp"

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
uint32_t __cdecl H(void* self, uint32_t eaxIn) {
    lab::rec(0, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M0() {
    __asm {
        push eax
        push ecx
        call H
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004CC9E0, 7, FUN_004cc9e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004CC9E0;
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004cc9e0(self, nullptr, a1); });
    }
}
