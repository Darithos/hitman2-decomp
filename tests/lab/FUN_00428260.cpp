// Differential test: FUN_00428260 (0x00428260, __thiscall(a), RET 4) against the original code. 0x00472240 (__thiscall, plain RET: returns [ecx+4]) is mocked and returns a value chosen
// per iteration so that (a - base) and [this+0x28] hit the boundaries of the two divisions by 0x70 (0, +-1, +-0x6F, +-0x70, +-0x71, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFF,
// random). The flag 0x08000000 at a+0x3C selects the `xor eax,eax` path. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428260.cpp"

namespace {
uint32_t g_t8260base = 0;
uint32_t __fastcall T8260Base(void* ecx, void*) {
    lab::rec(0x00472240, ecx);
    return g_t8260base;
}
uint32_t T8260Pick(lab::Rng& r) {
    static const uint32_t k[] = {0u, 1u, 0xFFFFFFFFu, 0x6Fu, 0x70u, 0x71u, 0xFFFFFF91u, 0xFFFFFF90u, 0xFFFFFF8Fu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x7FFFFF90u, 0x7FFFFFFFu - 0x70u, 0xDEu, 0xE0u, 0xE1u};
    return (r.below(3) == 0) ? r.u32() : k[r.below(sizeof k / sizeof k[0])];
}
} // namespace

LAB_TEST(0x00428260, 87, FUN_00428260) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00428260;
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&T8260Base);
    cm.sites({0x00428274});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t a[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        uint32_t f = h2::rd<uint32_t>(a, 0x3C);
        f = (c.rng.below(4) == 0) ? (f | 0x08000000u) : (f & ~0x08000000u);
        lab::put32(a, 0x3C, f);
        const uint32_t aa = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
        g_t8260base = aa - T8260Pick(c.rng);                  // a - base = the chosen difference
        lab::put32(self, 0x28, T8260Pick(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, aa); }, [&] { return h2::impl::FUN_00428260(self, nullptr, aa); });
    }
}
