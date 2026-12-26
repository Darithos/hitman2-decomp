// Differential test: ZBaseGeom_GetCen (0x005BCC50, __thiscall, one stack argument, RET 4, EAX = pOut): copies the dwords at this+0x30/0x34/0x38 to pOut+0/4/8, interleaving read and write. The output
// buffer is either a separate block or INSIDE `this` at a random dword offset (0x1C..0x40 step 4), so overlapping source/destination (the order of the reads and writes matters there) is driven.
// EAX (= pOut) and the memory of both blocks are compared.
#include "lab.h"
#include "../../src/engine/ZBaseGeom_GetCen.cpp"

LAB_TEST(0x005BCC50, 24, ZBaseGeom_GetCen) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005BCC50;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        void* const p = (c.rng.below(2) == 0) ? (void*)(out + 4 * c.rng.below(5)) : (void*)(self + 0x1C + 4 * c.rng.below(10));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::ZBaseGeom_GetCen(self, nullptr, p); });
    }
}
