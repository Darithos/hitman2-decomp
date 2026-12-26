// Differential test: ZVehicle_vf006 (0x00595370) against the original code. Lab v2: the six direct calls are mocked (tests/lab/callmock.h) and the stream's virtual slot 6 is a vtable mock:
//   0x005922B0 __thiscall RET 4 (this, stream): AL = success flag (zero about half of the time), bits 8..31 are junk -- the failure path returns that FULL EAX
//   0x0042BEA0 / 0x0042BDE0 / 0x0042BE20  __thiscall RET 4 (stream, ptr): ZLoadGame::operator>>; each returns a random value; the last one's upper 24 bits must survive in EAX
//   stream slot 6: __thiscall, 2 stack args (ptr, 4)
// The log records every `this` and argument, so the field pointers (this+0x1A3, 0x1A8, 0x1B4, 0x1C0, 0x25A, 0x1A7) and the call order are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZVehicle_vf006.cpp"

namespace {
uint32_t __fastcall ZVehicle_vf006_BaseMock(void* self, void*, uint32_t stream) {   // AL = 0 about half of the time; the upper 24 bits are random in both cases
    lab::rec(0x005922B0, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 0x100) ? (r & 0xFFFFFF00u) : (r | 1u);
}
}

LAB_TEST(0x00595370, 116, ZVehicle_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX as described in the header of the reimplementation
    const Fn original = (Fn)0x00595370;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);      // the stream's read(ptr, count)
    lab::CallMocks cm;
    cm.mock(0x005922B0, (void*)&ZVehicle_vf006_BaseMock);
    cm.mock(0x0042BEA0, (void*)&lab::MockU32<0x0042BEA0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x00595379, 0x005953A0, 0x005953AE, 0x005953BC, 0x005953CA, 0x005953D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x300];                               // two different `this` objects
    alignas(16) uint8_t stm[2][0x40];                                // two different stream objects, each with the mock vtable
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stm[0], sizeof stm[0]);
    sc.add(stm[1], sizeof stm[1]);
    for (int i = 0; i < 4000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        for (auto& s : stm) { lab::fill(c.rng, s, sizeof s); lab::putp(s, 0, vt.slot); }
        void* const self = obj[c.rng.u32() & 1];
        void* const stream = stm[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZVehicle_vf006(self, nullptr, stream); });
    }
}
