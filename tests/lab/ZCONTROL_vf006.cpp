// Differential test: ZCONTROL_vf006 (0x004BF1F0) against the original code. Lab v2: all direct callees are mocked:
//   0x0043F130  __thiscall(this, stream), RET 4: the base-class load. Only AL is tested; the mock returns AL == 0 one time in four, with random junk in EAX
//               bits 8..31 (on that path the original returns the callee's EAX untouched).
//   0x0042BDE0 ("stream >> int*") / 0x0042BE20 ("stream >> bool*")  __thiscall(stream, ptr), RET 4. The mocks log the stream and the ABSOLUTE pointer and store a
//               scripted value through it (4 bytes / 1 byte, like the real readers), so a wrong pointer shows in the log and in the post-state.
// EAX (full 32 bits): the 0x43F130 result when AL == 0, else (result of the last 0x42BDE0 call & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf006.cpp"

namespace {
uint32_t __fastcall BaseLoad(void* self, void*, void* stream) {
    lab::rec(0x0043F130, self, stream);
    const uint32_t r = lab::ret32();
    const uint32_t e = lab::ret32();
    return (e & 0xFFFFFF00u) | (((r & 3u) == 0u) ? 0u : (((r >> 8) & 0xFFu) | 1u));
}
uint32_t __fastcall ReadInt(void* stream, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, stream, p);
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall ReadBool(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BE20, stream, p);
    *p = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004BF1F0, 258, ZCONTROL_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                   // RET 4
    const Fn original = (Fn)0x004BF1F0;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&BaseLoad);
    cm.mock(0x0042BDE0, (void*)&ReadInt);
    cm.mock(0x0042BE20, (void*)&ReadBool);
    cm.sites({0x004BF1F9, 0x004BF20D, 0x004BF218, 0x004BF223, 0x004BF22E, 0x004BF239, 0x004BF244, 0x004BF24F, 0x004BF25D, 0x004BF26B, 0x004BF279,
              0x004BF287, 0x004BF295, 0x004BF2A3, 0x004BF2B1, 0x004BF2BF, 0x004BF2CD, 0x004BF2DB, 0x004BF2E6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t ctl[2][0xB0];
    alignas(16) uint8_t strm[0x40];
    lab::Scene sc;
    sc.add(ctl[0], sizeof ctl[0]);
    sc.add(ctl[1], sizeof ctl[1]);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, ctl[0], sizeof ctl[0]);
        lab::fill(c.rng, ctl[1], sizeof ctl[1]);
        lab::fill(c.rng, strm, sizeof strm);
        void* const self = ctl[c.rng.u32() & 1];
        void* const stream = (c.rng.below(8) == 0) ? reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32())) : static_cast<void*>(strm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZCONTROL_vf006(self, nullptr, stream); });
    }
}
