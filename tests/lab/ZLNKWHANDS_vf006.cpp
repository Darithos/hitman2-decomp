// Differential test: ZLNKWHANDS_vf006 (0x00480830). Lab v2: the three direct calls (0x0046F7C0 RET 4, 0x0046FAA0 RET 8 with ECX = this+0x293, 0x0042BDE0 RET 4) are mocked and log ECX and
// every argument; the two embedded sub-objects (this+0x30C / this+0x374, vtable pointer = their own dword 0) have a mock slot 1 (RET 8, args (stream, this)); the stream has a mock vtable
// whose slot 6 (RET 8, args (destination, byte count)) is called five times. The last call (0x0042BDE0) returns a random full EAX of which only bits 8..31 may survive (AL = 1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf006.cpp"

LAB_TEST(0x00480830, 162, ZLNKWHANDS_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00480830;
    lab::CallMocks cm;
    cm.mock(0x0046F7C0, (void*)&lab::MockU32<0x0046F7C0, void*>::fn);
    cm.mock(0x0046FAA0, (void*)&lab::MockU32<0x0046FAA0, void*, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.sites({0x00480839, 0x00480846, 0x004808C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSub, vtStream;
    vtSub.set(1, (void*)&lab::MockU32<1, void*, void*>::fn);
    vtStream.set(6, (void*)&lab::MockU32<6, void*, uint32_t>::fn);
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vtStream.slot);
        lab::putp(self, 0x30C, vtSub.slot);
        lab::putp(self, 0x374, vtSub.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLNKWHANDS_vf006(self, nullptr, stream); });
    }
}
