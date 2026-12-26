// Differential test: ZAnimDefsList_ZAnimDefsList (0x00457860, __thiscall constructor, no stack argument, plain RET) against the original code. Two different `this` blocks (0x90 bytes,
// the constructor touches 0x74); EAX = this is compared in full, and the post-state of both blocks (vtable dword, index -1, the zeroed fields and the 24-dword table; the bytes beyond 0x74 stay).
// The "this+0x10 / this+0x0C equals a slot of the constructor's own stack frame" branches (jz 0x0045788B, jz 0x00457899) cannot be taken by a heap object: only their fall-through is driven.
#include "lab.h"
#include "../../src/engine/ZAnimDefsList_ZAnimDefsList.cpp"

LAB_TEST(0x00457860, 89, ZAnimDefsList_ZAnimDefsList) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00457860;
    alignas(16) uint8_t obj[2][0x90];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAnimDefsList_ZAnimDefsList(self, nullptr); });
    }
}
