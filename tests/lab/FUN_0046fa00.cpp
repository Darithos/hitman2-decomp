// Differential test: FUN_0046fa00 (0x0046FA00, __thiscall, two stack arguments (stream, owner), RET 8) against the original code. Direct callees (mocked, ECX = the stream, one argument, RET 4, random
// full EAX): 0x0042BE00 (byte VALUE, site 0x0046FA10), 0x0042BEC0 (16-byte pointer, 0x0046FA1B), 0x0042BE80 (12-byte pointer, 0x0046FA26), 0x0042BDC0 (dword VALUE, sites 0x0046FA31 / FA40 / FA4B /
// FA86). The owner's slot 233 takes the four dwords of this+0x3D as FOUR stack arguments (a by-value struct, RET 0x10; mock logs them all) and is skipped when the first dword is 0 (driven both ways).
// EAX = (the last 0x0042BDC0 result & 0xFFFFFF00), compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0046fa00.cpp"

namespace {
uint32_t __fastcall syf_fa00_V233(void* self, void*, uint32_t a, uint32_t b, uint32_t c3, uint32_t d) { lab::rec(233, self, a, b, c3, d); return lab::ret32(); }
} // namespace

LAB_TEST(0x0046FA00, 147, FUN_0046fa00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0046FA00;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0046FA10, 0x0046FA1B, 0x0046FA26, 0x0046FA31, 0x0046FA40, 0x0046FA4B, 0x0046FA86});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t owner[0x40];
    lab::MockVT ovt;
    ovt.set(233, (void*)&syf_fa00_V233);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(owner, 0, ovt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x3D, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream, owner); },
                  [&] { return h2::impl::FUN_0046fa00(self, nullptr, stream, owner); });
    }
}
