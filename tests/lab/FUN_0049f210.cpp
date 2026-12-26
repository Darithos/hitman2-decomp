// Differential test: FUN_0049f210 (0x0049F210) against the original code: `push 0x49f220 ; call 0x005A1CFE ; pop ecx ; ret` (atexit-style registration, __cdecl, one argument).
// The callee is mocked at its call site 0x0049F215 with a __cdecl mock that logs its argument; EAX = the mock's full random result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0049f210.cpp"

namespace {
uint32_t __cdecl M5A1CFE_0049F210(uint32_t a) {
    lab::rec(0x005A1CFE, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0049F210, 12, FUN_0049f210) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0049F210;
    lab::CallMocks cm;
    cm.mock(0x005A1CFE, (void*)&M5A1CFE_0049F210);
    cm.sites({0x0049F215});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0049f210(); });
    }
}
