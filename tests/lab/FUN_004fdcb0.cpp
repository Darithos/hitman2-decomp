// Differential test: FUN_004fdcb0 (0x004FDCB0) against the original code. __thiscall, one stack argument (the stream, RET 4). The three stream helpers are mocked (each __thiscall on the STREAM
// with one stack argument, RET 4, logging ECX = the stream and the argument): 0x0042BE00 twice (the bytes at this+0x88 / this+0x89, zero-extended; the byte after a high-bit value shows a sign
// extension) and 0x0042BDC0 (the unaligned dword at this+0x76). The mock results are random, so EAX = (last result & 0xFFFFFF00) | 1 is compared in full. The flags dword at this+8 (bit 6
// cleared) is part of the compared post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004fdcb0.cpp"

LAB_TEST(0x004FDCB0, 62, FUN_004fdcb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004FDCB0;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004FDCC7, 0x004FDCD7, 0x004FDCE2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (c.rng.below(3) == 0) { self[0x88] = 0xFF; self[0x89] = 0x80; }                 // high-bit bytes: zero extension
        if (c.rng.below(3) == 0) lab::put32(self, 0x8, 0xFFFFFFFFu);                         // bit 6 set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004fdcb0(self, nullptr, stream); });
    }
}
