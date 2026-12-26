// Differential test: FUN_00403340 (0x00403340, true register convention: ECX and EDX are inputs, one stack argument, RET 4) against the original code. Direct callees (mocked, sites 0x00403350 0x00403358
// 0x004033CF 0x004033E2 0x004033FB 0x00403403): 0x00402A40 (cdecl, 1 argument), 0x00402A50 / 0x00402C70 (plain RET, no arguments), 0x00402F30 (__thiscall, ECX = S[0], plain RET). The runtime-resolved
// function pointer in the global 0x006A5400 points at a __stdcall mock of 9 arguments: it logs the 8 values and the whole 0x74-byte descriptor it is given (the zero fill and the 4 fields), then writes
// scripted dwords into the descriptor (S[0] is one of two values so the `prev == S[0]` exit is reached) and returns 0 about 1/4 of the time. The globals 0x006A5408 / 0x006A5414 / 0x006A584C are random
// inputs (declared), 0x0063B050 (an import slot read as a value) is whatever the lab image holds. a1 = 0 / 1 / 2 / 3 / 5 / larger. EAX = 1.
// LIMIT: the real descriptor-filling function and the callees are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00403340.cpp"

namespace {
uint32_t __cdecl k3340_A40(uint32_t a) { lab::rec(0x00402A40, nullptr, a); return lab::ret32(); }
uint32_t __cdecl k3340_A50() { lab::rec(0x00402A50, nullptr); return lab::ret32(); }
uint32_t __cdecl k3340_C70() { lab::rec(0x00402C70, nullptr); return lab::ret32(); }
uint32_t __fastcall k3340_F30(void* self, void*) { lab::rec(0x00402F30, self); return lab::ret32(); }
uint32_t __stdcall k3340_Fn(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t* S, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9) {
    lab::rec(0x006A5400, nullptr, a1, a2, a3, a5, a6, a7, a8, a9);
    for (int k = 0; k < 0x1D; ++k) lab::g_env.log.push_back(S[k]);
    for (int k = 0; k < 0x1D; ++k) S[k] = lab::ret32();
    S[0] = (lab::ret32() & 1) ? 0x11110000u : 0x22220000u;
    const uint32_t v = lab::ret32();
    return (v & 3) == 0 ? 0u : v;
}
} // namespace

LAB_TEST(0x00403340, 215, FUN_00403340) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00403340;
    lab::CallMocks cm;
    cm.mock(0x00402A40, (void*)&k3340_A40);
    cm.mock(0x00402A50, (void*)&k3340_A50);
    cm.mock(0x00402F30, (void*)&k3340_F30);
    cm.mock(0x00402C70, (void*)&k3340_C70);
    cm.sites({0x00403350, 0x00403358, 0x004033CF, 0x004033E2, 0x004033FB, 0x00403403});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t edxb[0xC0];
    lab::Scene sc;
    sc.add(edxb, sizeof edxb);
    sc.global(0x006A5400, 4);
    sc.global(0x006A5408, 4);
    sc.global(0x006A5414, 4);
    sc.global(0x006A584C, 4);
    static const uint32_t counts[] = {0, 1, 2, 3, 5, 9, 100};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, edxb, sizeof edxb);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A5400, (uint32_t)(uintptr_t)&k3340_Fn);
        const uint32_t a1 = counts[c.rng.below(7)];
        void* const ecxIn = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxIn, edxb, a1); }, [&] { return h2::impl::FUN_00403340(ecxIn, edxb, a1); });
    }
}
