// Differential test: FUN_005d6260 (0x005D6260, __thiscall, no argument, plain RET) against the original code. The callee 0x005C93B0 is __stdcall with two stack arguments (RET 8; it does not read ECX:
// its first instructions overwrite it) and is mocked by a logging __stdcall function whose result is a random full EAX. Cases: begin = [this] zero / non-zero, end = [this+8] equal to begin (size 0)
// or not, and a wrapped end < begin (size = a large unsigned difference). EAX is compared in full: size on the early paths, the callee's result on the call path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d6260.cpp"

namespace {
uint32_t __stdcall MFree(uint32_t p, uint32_t n) {
    lab::rec(0x005C93B0, nullptr, p, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005D6260, 23, FUN_005d6260) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005D6260;
    lab::CallMocks cm;
    cm.mock(0x005C93B0, (void*)&MFree);
    cm.sites({0x005D6271});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t begin = c.rng.u32(), end = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: begin = 0; break;
            case 1: end = begin; break;
            case 2: begin = 0; end = 0; break;
            case 3: end = begin + 1 + (c.rng.u32() & 0xFF); break;
            default: break;
        }
        lab::put32(self, 0, begin);
        lab::put32(self, 8, end);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005d6260(self, nullptr); });
    }
}
