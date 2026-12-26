// Differential test: ZGATE_vf128 (0x0043AAD0) against the original code: `add ecx,0x19; mov edx,4; jmp 0x005C7040` (tail call, E9 site 0x0043AAD8).
//   0x005C7040  register arguments ECX and EDX, no stack argument, plain RET, float result in ST0. The callee is mocked (the E9 site is rewritten to the mock): the mock is a
//   __fastcall(ecx, edx) that logs ECX and EDX and returns a scripted float in ST0, so the test sees the exact ECX (this+0x19) and EDX (4) that reach the callee and compares ST0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGATE_vf128.cpp"

namespace {
float __fastcall MockMatrixLen(void* ecx, void* edx) {
    lab::rec(0x005C7040, ecx, edx);
    return lab::retF();
}
} // namespace

LAB_TEST(0x0043AAD0, 13, ZGATE_vf128) {
    typedef float(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043AAD0;
    lab::CallMocks cm;
    cm.mock(0x005C7040, (void*)&MockMatrixLen);
    cm.sites({0x0043AAD8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGATE_vf128(self, nullptr); });
    }
}
