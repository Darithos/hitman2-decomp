// Differential test: ZTRACKLNKHM2_vf005 (0x00509F50) against the original code. Mocks:
//   0x00463D10  ZActor base write, __thiscall(this, stream), RET 4, random EAX (ignored)
//   0x0042BDC0  stream << int, __thiscall(ecx, value), RET 4: logs ECX and the value, returns a RANDOM FULL EAX. The original chains the vector-record writes (the result of one call is the
//               ECX of the next) and returns (last result & 0xFFFFFF00) | 1, so a version that uses the stream as `this` instead, or returns fewer bits, is caught
//   stream slot 4 ([eax+0x10], 2 stack args: ptr, byte count) logs the pointer and the bytes it points to (this+0x7A3, 2 bytes); slot 9 ([edx+0x24], 1 stack arg) logs the value
// The pointer vector at this+0x76E / 0x772 holds 0..8 element pointers to 3-dword records; begin == end (empty) happens often. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf005.cpp"

LAB_TEST(0x00509F50, 357, ZTRACKLNKHM2_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00509F50;
    typedef uint32_t U;
    lab::MockVT vtStream;
    vtStream.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);
    vtStream.set(9, (void*)&lab::MockU32<9, U>::fn);
    lab::CallMocks cm;
    cm.mock(0x00463D10, (void*)&lab::MockU32<0x00463D10, U>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, U>::fn);
    cm.sites({0x00509F5A, 0x00509F68, 0x00509F76, 0x00509F84, 0x00509F92, 0x00509FA0, 0x00509FAE, 0x00509FE3, 0x0050A005, 0x0050A00C, 0x0050A013,
              0x0050A032, 0x0050A044, 0x0050A056, 0x0050A068, 0x0050A07A, 0x0050A08C, 0x0050A09A, 0x0050A0A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint32_t vec[16];
    alignas(16) uint8_t recs[16][16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(vec, sizeof vec);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(stream, 0, vtStream.slot);
        const uint32_t k = (c.rng.below(5) == 0) ? 0u : c.rng.below(9);                 // element count 0..8
        for (int j = 0; j < 16; ++j) vec[j] = (uint32_t)(uintptr_t)recs[j];
        lab::putp(self, 0x76E, vec);
        lab::putp(self, 0x772, vec + k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZTRACKLNKHM2_vf005(self, nullptr, stream); });
    }
}
