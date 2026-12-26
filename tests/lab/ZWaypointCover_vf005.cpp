// Differential test: ZWaypointCover_vf005 (0x0050EDB0) against the original code. Lab v2: the three direct calls are mocked (tests/lab/callmock.h), all __thiscall with one stack arg:
//   0x0043BBF0 (base save, this = the waypoint; the mock's AL is 0 about half of the time, bits 8..31 are random junk and must come back unchanged on the early-RET path)
//   0x0042BDC0 (stream << int,  this = the stream)       0x0042BE00 (stream << bool, this = the stream; its random EAX bits 8..31 must show in our EAX: (r & 0xFFFFFF00) | 1)
// The original returns EAX = (callee EAX & 0xFFFFFF00) | 1 on the success path (`mov al,1`), so the lab compares all 32 bits of EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointCover_vf005.cpp"

namespace {
uint32_t __fastcall Cover005_BaseSave(void* self, void*, uint32_t stream) {
    lab::rec(0x0043BBF0, self, stream);
    uint32_t r = lab::ret32();                                       // random: AL takes any value, bits 8..31 are junk
    if (r & 1) r &= 0xFFFFFF00u;                                     // AL == 0 about half of the time (upper junk kept)
    return r;
}
} // namespace

LAB_TEST(0x0050EDB0, 54, ZWaypointCover_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x0050EDB0;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&Cover005_BaseSave);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x0050EDB9, 0x0050EDCD, 0x0050EDDA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);                         // +0x18 (dword) and +0x20 (byte, with random bytes after it) are logged through the callees' arguments
        if ((i & 7) == 0) self[0x20] = 0xFF;                         // a byte above 0x7F must be zero-extended, not sign-extended
        if ((i & 7) == 1) lab::put32(self, 0x20, 0xFFFFFF01u);       // the dword at +0x20 is NOT what is passed: only its low byte
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZWaypointCover_vf005(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
