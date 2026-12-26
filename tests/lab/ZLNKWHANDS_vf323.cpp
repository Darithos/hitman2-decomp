// Differential test: ZLNKWHANDS_vf323 (0x00481440) against the original code, with a mock vtable for the embedded sub-object.
// EAX at the RET is the callee's: the slot-3 mock is a naked pass-through mock that, like a real callee with an early exit, sometimes returns WITHOUT writing EAX (= the
// entry EAX, which the original leaves as `this` from its `mov eax,ecx`), sometimes writes only AL, sometimes a full random EAX. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf323.cpp"

namespace {
uint32_t __cdecl H3(void* ecxv, uint32_t arg, uint32_t eaxIn) {
    lab::rec(3, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                        // no write to EAX at all
    case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);   // only AL written
    default: return lab::ret32();                                // full EAX
    }
}
__declspec(naked) void M3() {               // __thiscall(ecx, arg) RET 4; calls H3(ecx, arg, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H3
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00481440, 19, ZLNKWHANDS_vf323) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00481440;
    lab::MockVT vt;
    vt.set(3, (void*)&M3);
    alignas(16) uint8_t self[0x380];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x30C, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf323(self, nullptr); });
    }
}
