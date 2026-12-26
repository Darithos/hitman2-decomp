// Differential test: FUN_0041a620 (0x0041A620) against the original code: `ecx = g[0x6A8C64]; call 0x0041A170; ecx = g[0x6A8C64] (re-read); jmp 0x0041A0E0`.
// Both callees (__thiscall, no stack arguments) are mocked at the call site 0x0041A626 and the tail-jump site 0x0041A631. The first mock REWRITES the global (as a real callee could),
// so only a reimplementation that re-reads it for the second call logs the same ECX. The global is declared (never dereferenced here: it is only passed as ECX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041a620.cpp"

namespace {
uint32_t __fastcall M41A170(void* self, void*) {
    lab::rec(0x0041A170, self);
    h2::gset<uint32_t>(0x006A8C64, lab::ret32());          // the mock changes the global (declared; restored between the two runs)
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041A620, 22, FUN_0041a620) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041A620;
    lab::CallMocks cm;
    cm.mock(0x0041A170, (void*)&M41A170);
    cm.mock(0x0041A0E0, (void*)&lab::MockU32<0x0041A0E0>::fn);
    cm.sites({0x0041A626, 0x0041A631});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.global(0x006A8C64, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        void* self = (void*)(uintptr_t)c.rng.u32();            // ECX at entry: ignored by the function
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041a620(self, nullptr); });
    }
}
