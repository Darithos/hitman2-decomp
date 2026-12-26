// Differential test: FUN_005dd240 (0x005DD240, __thiscall, no stack argument, plain RET): `return 0x005F4400([this])` (operator_delete: __cdecl, one stack argument, `push eax ; call ; pop ecx ; ret`).
// The callee is mocked at its call site 0x005DD243 with a __cdecl mock that logs the argument and returns a scripted full EAX; the function must return exactly that EAX (the real callee writes EAX
// first thing, so no entry EAX leaks through). The call log (argument = [this]) and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dd240.cpp"

namespace {
uint32_t __cdecl MFree(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DD240, 10, FUN_005dd240) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD240;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MFree);
    cm.sites({0x005DD243});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd240(self, nullptr); });
    }
}
