// Differential test: FUN_00442190 (0x00442190, __cdecl, no argument, plain RET) against the original code. 0x005A1CFE (atexit-style registrar: __cdecl, one stack argument, plain RET, writes
// all of EAX) is mocked by a __cdecl mock that logs the pushed argument (the address 0x004421A0) and returns a random value, which must come back as EAX unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00442190.cpp"

namespace {
uint32_t __cdecl M5A1CFE(uint32_t a) {
    lab::rec(0x005A1CFE, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00442190, 12, FUN_00442190) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00442190;
    lab::CallMocks cm;
    cm.mock(0x005A1CFE, (void*)&M5A1CFE);
    cm.sites({0x00442195});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00442190(); });
}
