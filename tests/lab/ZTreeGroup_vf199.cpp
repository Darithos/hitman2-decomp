// Differential test: ZTreeGroup_vf199 (0x004573F0) against the original code, with five child objects at the unaligned fields. The full EAX is compared.
// The child's slot 3 (two stack arguments, RET 8) is mocked with a NAKED pass-through that logs this, both arguments and the EAX it is entered with (the original enters it with EAX = `value`,
// the third argument of the function) and then either returns with EAX untouched (a bare ret, like some real slot-3 methods), writes only AL, or writes a full random EAX. A reimplementation
// that does not preload EAX = value returns the wrong value on the first two kinds and logs a different entry EAX.
#include "lab.h"
#include "../../src/engine/ZTreeGroup_vf199.cpp"

namespace {
uint32_t __cdecl H3(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(3, ecxv, a[0], a[1], eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL
    default: return lab::ret32();                                              // writes all of EAX
    }
}
__declspec(naked) void M3() {               // __thiscall, two stack arguments, RET 8: calls H3(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H3
        add  esp, 12
        ret  8
    }
}
} // namespace

LAB_TEST(0x004573F0, 23, ZTreeGroup_vf199) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);     // EAX = result of the vf3 call
    const Fn original = (Fn)0x004573F0;
    lab::MockVT vt;
    vt.set(3, (void*)&M3);
    alignas(16) uint8_t self[0x90], child[5][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        for (int k = 0; k < 5; ++k) {
            lab::putp(child[k], 0, vt.slot);
            lab::putp(self, 0x5D + 4 * k, child[k]);
        }
        const uint32_t index = c.rng.below(5), unused = c.rng.u32(), value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, unused, value); }, [&] { return h2::impl::ZTreeGroup_vf199(self, nullptr, index, unused, value); });
    }
}
