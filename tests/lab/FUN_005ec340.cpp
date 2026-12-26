// Differential test: FUN_005ec340 (0x005EC340, __thiscall, no stack args, plain RET). The callee 0x005C2080 (register convention: ECX and EDX are inputs, RET 0, result dead) is mocked
// with a __fastcall(ecx, edx) logger. The record at [this+0x48ab] points into test memory; its size field (+4) is set by the function itself to 0x44. LIMIT: the real callee never runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ec340.cpp"

namespace {
void __fastcall m2080(void* ecx, void* edx) { lab::rec(0x005C2080, ecx, edx); }
}

LAB_TEST(0x005EC340, 83, FUN_005ec340) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EC340;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&m2080);
    cm.sites({0x005EC35D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4900];
    alignas(16) uint8_t rec[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        const uint32_t p = (uint32_t)(uintptr_t)rec + (c.rng.u32() & 0x3F);
        memcpy(self + 0x48ab, &p, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ec340(self, nullptr); });
    }
}
