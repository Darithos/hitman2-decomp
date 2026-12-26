// Differential test: CConfigReader_ExtractMappingActivation (0x00406CB0, __thiscall(word), RET 4) against the original code. 0x00619070 (__cdecl, two args: word, keyword address; plain RET)
// is mocked: it logs both pointers and returns 0 exactly when the keyword is the one chosen for the iteration (one of the nine, or none), else a random non-zero int. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CConfigReader_ExtractMappingActivation.cpp"

namespace {
uint32_t g6cb0Target = 0;
uint32_t __cdecl k6cb0_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return b == g6cb0Target ? 0u : (r | 1u);
}
}

LAB_TEST(0x00406CB0, 328, CConfigReader_ExtractMappingActivation) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, const char*);
    const Fn original = (Fn)0x00406CB0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&k6cb0_Cmp);
    cm.sites({0x00406CD8, 0x00406CF9, 0x00406D1A, 0x00406D3B, 0x00406D5C, 0x00406D7D, 0x00406D9E, 0x00406DBF, 0x00406DE0});
    if (!cm.ok()) c.fail("call mock setup failed");
    static const uint32_t kStr[10] = {0x00680E94u, 0x00680E58u, 0x00680E8Cu, 0x00681210u, 0x00680E98u, 0x00680E6Cu, 0x00680E60u, 0x00680E84u, 0x00680EA0u, 0u};
    alignas(16) uint8_t self[0xC0], word[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(word, sizeof word);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, word, sizeof word);
        g6cb0Target = kStr[i % 10];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, (const char*)word); },
                  [&] { return h2::impl::CConfigReader_ExtractMappingActivation(self, nullptr, (const char*)word); });
    }
}
