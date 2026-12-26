// Differential test: ZWaypointCover_vf006 (0x0050EDF0) against the original code. Lab v2: the three direct calls are mocked (tests/lab/callmock.h), all __thiscall with one stack arg:
//   0x0043BC30 (base load, this = the waypoint; the mock's AL is 0 about half of the time, bits 8..31 are random junk and must come back unchanged on the early-RET path)
//   0x0042BDE0 (stream >> int*,  this = the stream)       0x0042BE20 (stream >> bool*, this = the stream; its random EAX bits 8..31 must show in our EAX: (r & 0xFFFFFF00) | 1)
// The two stream mocks WRITE through the pointer they get (dword at +0x18, byte at +0x20 of the waypoint), so a wrong pointer shows up in the post-state. The original returns
// EAX = (callee EAX & 0xFFFFFF00) | 1 on the success path (`mov al,1`), so the lab compares all 32 bits of EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointCover_vf006.cpp"

namespace {
uint32_t __fastcall Cover006_BaseLoad(void* self, void*, uint32_t stream) {
    lab::rec(0x0043BC30, self, stream);
    uint32_t r = lab::ret32();                                       // random: AL takes any value, bits 8..31 are junk
    if (r & 1) r &= 0xFFFFFF00u;                                     // AL == 0 about half of the time (upper junk kept)
    return r;
}
uint32_t __fastcall Cover006_ReadInt(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream);                                    // the destination is inside the waypoint object: compared through the post-state, not by address
    *dst = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Cover006_ReadBool(void* stream, void*, uint8_t* dst) {
    lab::rec(0x0042BE20, stream);
    *dst = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();                                             // random EAX: bits 8..31 reach our result
}
} // namespace

LAB_TEST(0x0050EDF0, 52, ZWaypointCover_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x0050EDF0;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&Cover006_BaseLoad);
    cm.mock(0x0042BDE0, (void*)&Cover006_ReadInt);
    cm.mock(0x0042BE20, (void*)&Cover006_ReadBool);
    cm.sites({0x0050EDF9, 0x0050EE0D, 0x0050EE18});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZWaypointCover_vf006(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
