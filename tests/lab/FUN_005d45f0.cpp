// Differential test: FUN_005d45f0 (0x005D45F0, `mov ecx,[esp+8] ; call 0x005D4600 ; ret 8`) against the original code. 0x005D4600 (thiscall, plain RET, no stack
// argument, read from the exe bytes) is mocked at the call site 0x005D45F4 by MockU32 (logs ECX, returns a scripted value, zero sometimes). Both stack arguments are
// random (the first is unread); the call log and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d45f0.cpp"

LAB_TEST(0x005D45F0, 12, FUN_005d45f0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, void*);
    const Fn original = (Fn)0x005D45F0;
    lab::CallMocks cm;
    cm.mock(0x005D4600, (void*)&lab::MockZ<0x005D4600>::fn);
    cm.sites({0x005D45F4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        const uint32_t a1 = c.rng.u32();
        void* p = (void*)(uintptr_t)c.rng.u32();
        void* junkEcx = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, p); }, [&] { return h2::impl::FUN_005d45f0(junkEcx, nullptr, a1, p); });
    }
}
