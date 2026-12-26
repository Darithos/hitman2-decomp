// Differential test: FUN_004cc8f0 (0x004CC8F0, `push 0x004CC900 ; call 0x005A1CFE ; pop ecx ; ret`) against the original code. 0x005A1CFE is __cdecl with one argument (plain `ret`, the stub cleans with
// `pop ecx`), mocked with a __cdecl mock that logs its argument (must be 0x004CC900) and returns a scripted full EAX. The original is a __cdecl function without arguments; EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cc8f0.cpp"

namespace {
uint32_t __cdecl M5A1CFE(uint32_t a) {
    lab::rec(0x005A1CFE, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004CC8F0, 12, FUN_004cc8f0) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004CC8F0;
    lab::CallMocks cm;
    cm.mock(0x005A1CFE, (void*)&M5A1CFE);
    cm.sites({0x004CC8F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_004cc8f0(); });
    }
}
