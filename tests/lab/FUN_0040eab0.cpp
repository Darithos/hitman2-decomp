// Differential test: FUN_0040eab0 (0x0040EAB0) against the original code. The string constructor 0x005B2980 (thiscall, ECX = out, 1 stack argument) is mocked: the call log
// records ECX and the argument; the returned pointer (EAX = out) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040eab0.cpp"

LAB_TEST(0x0040EAB0, 33, FUN_0040eab0) {
    typedef void*(__thiscall * Fn)(void*, void*, const char*);
    const Fn original = (Fn)0x0040EAB0;
    lab::CallMocks cm;
    cm.mock(0x005B2980, (void*)&lab::MockU32<0x005B2980, const char*>::fn);     // __thiscall, RET 4
    cm.sites({0x0040EAC5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t out[0x40];
    char src[16] = "abc";
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const char* s = (c.rng.below(5) == 0) ? nullptr : src;
        void* o = out + c.rng.below(8) * 4;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o, s); }, [&] { return h2::impl::FUN_0040eab0(self, nullptr, o, s); });
    }
}
