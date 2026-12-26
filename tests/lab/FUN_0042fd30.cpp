// Differential test: FUN_0042fd30 (0x0042FD30, __cdecl, no argument, plain RET: `push 0x0042FD40 ; call 0x005A1CFE ; pop ecx ; ret`) against the original code. 0x005A1CFE (atexit-style registrar:
// __cdecl, one stack argument, plain RET, writes all of EAX) is mocked by a __cdecl mock that logs the pushed argument (the address 0x0042FD40) and returns a random value, which must come back
// as EAX unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042fd30.cpp"

namespace {
uint32_t __cdecl M5A1CFE(uint32_t a) {
    lab::rec(0x005A1CFE, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042FD30, 12, FUN_0042fd30) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0042FD30;
    lab::CallMocks cm;
    cm.mock(0x005A1CFE, (void*)&M5A1CFE);
    cm.sites({0x0042FD35});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0042fd30(); });
}
