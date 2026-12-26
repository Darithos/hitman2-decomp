// Differential test: ZLIGHT_vf006 (0x00442B10) against the original code. Lab v2: the two direct calls are mocked (tests/lab/callmock.h), both __thiscall with one stack arg:
//   0x0043BC30 (base load, this = the light; the mock's AL is 0 about half of the time, bits 8..31 are random junk and must come back unchanged on the early-RET path)
//   0x0042BDE0 (stream >> int*, this = the stream; its random EAX bits 8..31 must show in our EAX: (r & 0xFFFFFF00) | 1)
// The stream mock WRITES a dword through the pointer it gets (this+0x18 of the light), so a wrong pointer shows up in the post-state; the pointer itself is also logged (the same
// block is used by the original and ours, so the address is comparable). The original returns EAX = (callee EAX & 0xFFFFFF00) | 1 on the success path (`mov al,1`), so the lab
// compares all 32 bits of EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIGHT_vf006.cpp"

namespace {
uint32_t __fastcall Light006_BaseLoad(void* self, void*, uint32_t stream) {
    lab::rec(0x0043BC30, self, stream);
    uint32_t r = lab::ret32();                                       // random: AL takes any value, bits 8..31 are junk
    if (r & 1) r &= 0xFFFFFF00u;                                     // AL == 0 about half of the time (upper junk kept)
    return r;
}
uint32_t __fastcall Light006_ReadInt(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream, dst);
    *dst = lab::ret32();
    return lab::ret32();                                             // random EAX: bits 8..31 reach our result
}
} // namespace

LAB_TEST(0x00442B10, 41, ZLIGHT_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x00442B10;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&Light006_BaseLoad);
    cm.mock(0x0042BDE0, (void*)&Light006_ReadInt);
    cm.sites({0x00442B19, 0x00442B2D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZLIGHT_vf006(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
