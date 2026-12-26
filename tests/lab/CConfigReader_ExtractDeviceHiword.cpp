// Differential test: CConfigReader_ExtractDeviceHiword (0x00406E00, one stack argument, RET 4, no ECX). The compare 0x00619070 (__cdecl, 2 args, plain RET) is mocked and logs both arguments;
// it returns 0 about a third of the time per call (scripted), else a random non-zero value, so all three exits are driven. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CConfigReader_ExtractDeviceHiword.cpp"

namespace {
uint32_t __cdecl M9070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00406E00, 84, CConfigReader_ExtractDeviceHiword) {
    typedef uint32_t(__stdcall * Fn)(const char*);
    const Fn original = (Fn)0x00406E00;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M9070);
    cm.sites({0x00406E0B, 0x00406E24, 0x00406E3E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) char str[16] = "abc";
    lab::Scene sc;
    sc.add(str, sizeof str);
    for (int i = 0; i < 3000; ++i) {
        lab::Both(c, sc, c.rng.u32(), [&] { return original(str); }, [&] { return h2::impl::CConfigReader_ExtractDeviceHiword(nullptr, nullptr, str); });
    }
}
