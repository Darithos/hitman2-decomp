// Differential test: FUN_004b4c00 (0x004B4C00, constructor) against the original code. __thiscall(this), plain RET. The base constructor 0x0048AF30 (__thiscall, no stack argument, plain
// RET, reads ECX first) is mocked at 0x004B4C03 and logs ECX. EAX = this is compared in full, and so is the post-state of `this` (flag 0x20, the three cleared fields, the vtable).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004b4c00.cpp"

LAB_TEST(0x004B4C00, 39, FUN_004b4c00) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B4C00;
    lab::CallMocks cm;
    cm.mock(0x0048AF30, (void*)&lab::MockU32<0x0048AF30>::fn);
    cm.sites({0x004B4C03});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004b4c00(self, nullptr); });
    }
}
