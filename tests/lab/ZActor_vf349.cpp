// Differential test: ZActor_vf349 (0x00469E60) against the original code. All four callees mocked: 0x619070 (__strcmpi, __cdecl, logs both pointers; zero about 1/3 of the time),
//   0x5B2020 (register call ECX = string, EDX = pattern, plain RET; zero/non-zero), 0x5A1371 (__cdecl, 1 argument, random int). The constant prefix string at 0x006867B0 is real.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf349.cpp"

namespace {
uint32_t __cdecl M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
uint32_t __fastcall M5B2020(uint32_t s, uint32_t pat) {
    lab::rec(0x005B2020u, nullptr, s, pat);
    const uint32_t r = lab::ret32();
    return (r & 1) ? r : 0u;
}
uint32_t __cdecl M5A1371(uint32_t p) {
    lab::rec(0x005A1371u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00469E60, 114, ZActor_vf349) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x00469E60;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.mock(0x005A1371, (void*)&M5A1371);
    cm.sites({0x00469E6B, 0x00469E86, 0x00469EA2, 0x00469EBC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t str[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, str, sizeof str);
        const char* s = (const char*)(str + c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::ZActor_vf349(self, nullptr, s); });
    }
}
