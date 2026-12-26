// Differential test: ZTRACKLNKHM2_vf006 (0x0050A0C0) against the original code. Mocks:
//   0x00464120  ZActor base read, __thiscall(this, stream), RET 4, random EAX (ignored)
//   0x0042BDE0  stream >> int*, __thiscall(stream, ptr), RET 4: logs ECX and the pointer (a pointer into `this`, identical for both sides), returns a RANDOM FULL EAX; the original returns
//               (last result & 0xFFFFFF00) | 1
//   0x0050A1B0  vector load, __thiscall(this+0x76E, stream), RET 4: logs ECX and the stream, random EAX (ignored)
//   stream slot 6 ([eax+0x18], 2 stack args: ptr, byte count): MockBytesIn writes scripted bytes at this+0x7A3 (the post-state shows a wrong pointer or count);
//   stream slot 11 ([edx+0x2c], no stack args): random value that the original stores at this+0x79F
// EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf006.cpp"

LAB_TEST(0x0050A0C0, 237, ZTRACKLNKHM2_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050A0C0;
    typedef uint32_t U;
    lab::MockVT vtStream;
    vtStream.set(6, (void*)&lab::MockBytesIn<6>::fn);
    vtStream.set(11, (void*)&lab::MockU32<11>::fn);
    lab::CallMocks cm;
    cm.mock(0x00464120, (void*)&lab::MockU32<0x00464120, U>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, U>::fn);
    cm.mock(0x0050A1B0, (void*)&lab::MockU32<0x0050A1B0, U>::fn);
    cm.sites({0x0050A0C9, 0x0050A0D7, 0x0050A0E5, 0x0050A0F3, 0x0050A101, 0x0050A10F, 0x0050A11D, 0x0050A146, 0x0050A154, 0x0050A15F, 0x0050A16A,
              0x0050A175, 0x0050A180, 0x0050A18B, 0x0050A196, 0x0050A1A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZTRACKLNKHM2_vf006(self, nullptr, stream); });
    }
}
