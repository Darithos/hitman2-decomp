// Differential test: ZGeomBuffer_GeomPtrToRef_00428370 (0x00428370, __thiscall, 1 stack arg, RET 4) against the original. Mocked direct calls: 0x00472240 (returns the scripted buffer base
// g_base, receiver logged), 0x004282C0 / 0x004282F0 (RET 4, results random: 0 half the time for the lookup), 0x004282D0 (RET 8). The arguments straddle base + [this+0x28]
// (below / equal / above) and include 0; [this+0x24] is 0 or non-zero.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomBuffer_GeomPtrToRef_00428370.cpp"

namespace {
uint32_t g_base = 0;
uint32_t __fastcall Mock_472240(void* self, void*) { lab::rec(0x00472240, self); return g_base; }
}

LAB_TEST(0x00428370, 109, ZGeomBuffer_GeomPtrToRef_00428370) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00428370;
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&Mock_472240);
    cm.mock(0x004282C0, (void*)&lab::MockZ<0x004282C0, uint32_t>::fn);
    cm.mock(0x004282F0, (void*)&lab::MockU32<0x004282F0, uint32_t>::fn);
    cm.mock(0x004282D0, (void*)&lab::MockU32<0x004282D0, uint32_t, uint32_t>::fn);
    cm.sites({0x0042838E, 0x0042839D, 0x004283AB, 0x004283B6, 0x004283C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        g_base = 0x1000u + c.rng.below(0x10000);
        const uint32_t size = c.rng.below(0x1000);
        lab::put32(self, 0x28, size);
        if (c.rng.below(4) == 0) lab::put32(self, 0x24, 0);
        uint32_t ptr;
        switch (c.rng.below(6)) {
            case 0: ptr = 0; break;
            case 1: ptr = g_base + size; break;            // equal: not below -> lookup path
            case 2: ptr = g_base + size - 1; break;        // just below: direct form
            case 3: ptr = g_base + size + 1 + c.rng.below(0x100); break;
            case 4: ptr = g_base + c.rng.below(size + 1); break;
            default: ptr = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ptr); }, [&] { return h2::impl::ZGeomBuffer_GeomPtrToRef_00428370(self, nullptr, ptr); });
    }
}
