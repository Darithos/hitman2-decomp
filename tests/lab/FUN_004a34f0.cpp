// Differential test: FUN_004a34f0 (0x004A34F0) against the original code: `push 0x4a3500 ; call 0x005A1CFE ; pop ecx ; ret` (atexit-style registration, __cdecl, one argument).
// The callee is mocked at its call site 0x004A34F5 with a __cdecl mock that logs its argument; EAX = the mock's full random result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004a34f0.cpp"

namespace {
uint32_t __cdecl M5A1CFE_004A34F0(uint32_t a) {
    lab::rec(0x005A1CFE, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A34F0, 12, FUN_004a34f0) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004A34F0;
    lab::CallMocks cm;
    cm.mock(0x005A1CFE, (void*)&M5A1CFE_004A34F0);
    cm.sites({0x004A34F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_004a34f0(); });
    }
}
