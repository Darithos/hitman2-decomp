// Differential test: FUN_005dd950 (0x005DD950, __thiscall, no stack argument, plain RET): `return 0x005C93B0([this], 0x1D)`. The callee takes TWO stack arguments (RET 8, __stdcall-like, ECX not read: it
// overwrites EAX/ECX first) and is mocked at its call site 0x005DD955 with a __stdcall mock logging both arguments and returning a scripted full EAX; the function must return exactly that EAX.
// The call log (first argument = [this], second = 0x1D) and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dd950.cpp"

namespace {
uint32_t __stdcall MFree(uint32_t p, uint32_t n) {
    lab::rec(0x005C93B0, nullptr, p, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DD950, 11, FUN_005dd950) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD950;
    lab::CallMocks cm;
    cm.mock(0x005C93B0, (void*)&MFree);
    cm.sites({0x005DD955});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd950(self, nullptr); });
    }
}
