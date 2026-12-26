// Differential test: FUN_004273a0 (0x004273A0, __thiscall, stream argument, RET 4) against the original. Stream slots 3 (1 arg) and 6 (2 args, writes the next scripted index through the out
// pointer, -1 one time in four) are mocked; 0x00472240 (thiscall, plain RET) returns the base of a 4-record array (stride 0x70); 0x005BA620 (thiscall) and 0x005BDA30 (cdecl, 1 arg) are mocked.
// The flag dword at +0x3C of each record has bit 26 set or clear. EAX compared in full (always 0xFFFFFFFF).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004273a0.cpp"

namespace {
uint32_t g_base4273 = 0;
uint32_t __fastcall Mock_472240(void* self, void*) { lab::rec(0x00472240, self); return g_base4273; }
uint32_t __cdecl Mock_5BDA30(uint32_t a) { lab::rec(0x005BDA30, nullptr, a); return lab::ret32(); }
uint32_t __fastcall Mock_S6(void* self, void*, uint32_t* out, uint32_t n) {
    lab::rec(6, self, n);
    const uint32_t r = lab::ret32();
    *out = (r & 3) == 0 ? 0xFFFFFFFFu : (r >> 8) % 4;
    return lab::ret32();
}
}

LAB_TEST(0x004273A0, 112, FUN_004273a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004273A0;
    lab::MockVT svt;
    svt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    svt.set(6, (void*)&Mock_S6);
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&Mock_472240);
    cm.mock(0x005BA620, (void*)&lab::MockU32<0x005BA620>::fn);
    cm.mock(0x005BDA30, (void*)&Mock_5BDA30);
    cm.sites({0x004273B5, 0x004273E5, 0x004273EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t recs[4 * 0x70 + 0x10];
    g_base4273 = (uint32_t)(uintptr_t)recs;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(stream, 0, svt.slot);
        for (uint32_t k = 0; k < 4; ++k) lab::put32(recs, k * 0x70 + 0x3C, c.rng.below(2) ? 0x04000000u | c.rng.u32() : c.rng.u32() & ~0x04000000u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004273a0(self, nullptr, stream); });
    }
}
