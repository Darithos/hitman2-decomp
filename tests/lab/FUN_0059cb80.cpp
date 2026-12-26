// Differential test: FUN_0059cb80 (0x0059CB80) against the original code. __thiscall, 1 stack argument (RET 4); copies this+0x10..0x18 to the output triple; EAX = the output pointer.
#include "lab.h"
#include "../../src/engine/FUN_0059cb80.cpp"

LAB_TEST(0x0059CB80, 24, FUN_0059cb80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0059CB80;
    alignas(16) uint8_t self[0x30], out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_0059cb80(self, nullptr, out); });
    }
}
