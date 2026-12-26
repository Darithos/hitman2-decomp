// Differential test: FUN_00415c70 (0x00415C70) against the original code: `ecx = 0x00415C00(this); return 0x00415C30()` with the tail `jmp`.
// 0x00415C00 and 0x00415C30 (both __thiscall, no stack arguments, full-EAX results; they import kernel32 and cannot run in the lab) are mocked at the call site 0x00415C70
// and the tail-jump site 0x00415C77. The second mock logs its ECX, which must be the first mock's result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00415c70.cpp"

LAB_TEST(0x00415C70, 12, FUN_00415c70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00415C70;
    lab::CallMocks cm;
    cm.mock(0x00415C00, (void*)&lab::MockU32<0x00415C00>::fn);
    cm.mock(0x00415C30, (void*)&lab::MockU32<0x00415C30>::fn);
    cm.sites({0x00415C70, 0x00415C77});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        void* self = (void*)(uintptr_t)c.rng.u32();      // only passed on to the mock, never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00415c70(self, nullptr); });
    }
}
