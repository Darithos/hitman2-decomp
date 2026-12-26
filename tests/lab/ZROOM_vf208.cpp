// Differential test: ZROOM_vf208 (0x0044F0C0) against the original code. Lab v2 + global 0x006A8C88 (g_pInt3Handler: null = the INT3 path, else a logging mock function).
//   Four stack arguments (not read by the function), random. The INT3 path runs in both the original and the reimplementation: a vectored exception handler of this test skips the
//   breakpoint and logs it. Full EAX compared (always 0). NOTE: the INT3 sits at 0x0044F0D0, just past the 16-byte body, so it is not part of the coverage count; the null path is
//   nevertheless driven and compared (the original continues at 0x0044F0D1 = `xor eax,eax; ret 0x10`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf208.cpp"

namespace {
int g_bp = 0;
LONG CALLBACK SkipBreak(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (*reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip) == 0xCC) e->ContextRecord->Eip += 1;
    ++g_bp;
    lab::rec(0xCCCCCCCCu, nullptr);
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl Hook() { lab::rec(0x006A8C88u, nullptr); }
}

LAB_TEST(0x0044F0C0, 17, ZROOM_vf208) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044F0C0;
    PVOID veh = AddVectoredExceptionHandler(1, SkipBreak);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.u32() & 1) ? (uint32_t)(uintptr_t)&Hook : 0u);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc, d); }, [&] { return h2::impl::ZROOM_vf208(self, nullptr, a, b, cc, d); });
    }
    RemoveVectoredExceptionHandler(veh);
    if (g_bp == 0) c.fail("the INT3 path was never taken");
}
