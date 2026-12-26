// Differential test: FUN_005f2610 (0x005F2610): five calls through .bss function pointers (0x006CD234, 0x006CD244, 0x006CD1E4, 0x006CD1DC, 0x006CD1F0), then
// `jmp 0x005F1CE0` (mocked at the jmp site 0x005F263E: __cdecl, no stack argument, returns a scripted full EAX).
//   The five pointer dwords are declared globals; per case they are randomised and then set to five DISTINCT logging __cdecl mocks (0 or 1 argument, no pop: the
//   original removes all four pushed dwords with one `add esp,0x10`). Each mock logs its own id and its argument and returns a scripted EAX, so the log shows
//   which pointer is called when, with which value (ctx / dev / 0) in which order. LIMIT: the real targets (filled at run time by the sound code) never run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f2610.cpp"

namespace {
uint32_t __cdecl M5F2610_234() { lab::rec(0x006CD234u, nullptr); return lab::ret32(); }
uint32_t __cdecl M5F2610_244(uint32_t a) { lab::rec(0x006CD244u, nullptr, a); return lab::ret32(); }
uint32_t __cdecl M5F2610_1E4(uint32_t a) { lab::rec(0x006CD1E4u, nullptr, a); return lab::ret32(); }
uint32_t __cdecl M5F2610_1DC(uint32_t a) { lab::rec(0x006CD1DCu, nullptr, a); return lab::ret32(); }
uint32_t __cdecl M5F2610_1F0(uint32_t a) { lab::rec(0x006CD1F0u, nullptr, a); return lab::ret32(); }
uint32_t __cdecl M5F2610_5F1CE0() { lab::rec(0x005F1CE0u, nullptr); return lab::ret32(); }
} // namespace

LAB_TEST(0x005F2610, 51, FUN_005f2610) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x005F2610;
    lab::CallMocks cm;
    cm.mock(0x005F1CE0, (void*)&M5F2610_5F1CE0);
    cm.sites({0x005F263E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CD1DC, 4);
    sc.global(0x006CD1E4, 4);
    sc.global(0x006CD1F0, 4);
    sc.global(0x006CD234, 4);
    sc.global(0x006CD244, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006CD234, (uint32_t)(uintptr_t)&M5F2610_234);
        sc.setG<uint32_t>(0x006CD244, (uint32_t)(uintptr_t)&M5F2610_244);
        sc.setG<uint32_t>(0x006CD1E4, (uint32_t)(uintptr_t)&M5F2610_1E4);
        sc.setG<uint32_t>(0x006CD1DC, (uint32_t)(uintptr_t)&M5F2610_1DC);
        sc.setG<uint32_t>(0x006CD1F0, (uint32_t)(uintptr_t)&M5F2610_1F0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_005f2610(); });
    }
}
