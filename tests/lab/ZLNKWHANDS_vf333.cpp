// Differential test: ZLNKWHANDS_vf333 (0x00481AD0) against the original code, with a mock vtable for slot 7 of the embedded sub-object (all eight arguments are logged).
// EAX at the RET is the callee's: the slot-7 mock is a naked pass-through mock that, like a real callee with an early exit, sometimes returns WITHOUT writing EAX (= the
// entry EAX, which the original leaves as `this` from its `mov eax,ecx`), sometimes writes only AL, sometimes a full random EAX. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf333.cpp"

namespace {
uint32_t __cdecl H7(void* ecxv, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t eaxIn) {
    lab::rec(7, ecxv, a0, a1, a2, a3, a4, a5, a6, a7);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                        // no write to EAX at all
    case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);   // only AL written
    default: return lab::ret32();                                // full EAX
    }
}
__declspec(naked) void M7() {               // __thiscall(ecx, 8 stack dwords) RET 0x20; calls H7(ecx, a0..a7, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 36]       // a7  (after the push of eax the first argument is at esp+8; each push moves esp, the same displacement picks the next lower one)
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]       // a0
        push ecx
        call H7
        add  esp, 40
        ret  0x20
    }
}
} // namespace

LAB_TEST(0x00481AD0, 72, ZLNKWHANDS_vf333) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00481AD0;
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t self[0x380];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x374, vt.slot);
        const uint32_t a[7] = {c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32()};
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, [&] { return h2::impl::ZLNKWHANDS_vf333(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); });
    }
}
