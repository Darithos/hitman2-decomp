// Differential test: ZCONTROL_vf005 (0x004BF0E0) against the original code. Lab v2: all direct callees are mocked:
//   0x0043F0B0  __thiscall(this, stream), RET 4: the base-class save. Only AL is tested; the mock returns AL == 0 one time in four, with random junk in EAX
//               bits 8..31 (on that path the original returns the callee's EAX untouched).
//   0x0042BDC0 ("stream << int") / 0x0042BE00 ("stream << bool")  __thiscall(stream, value), RET 4. The mock logs the stream and the value, then rewrites a random
//               dword of the control, so a version that reads a field earlier than "immediately before its own call" logs a different value.
// EAX (full 32 bits): the 0x43F0B0 result when AL == 0, else (result of the last 0x42BDC0 call & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;

uint32_t __fastcall BaseSave(void* self, void*, void* stream) {
    lab::rec(0x0043F0B0, self, stream);
    const uint32_t r = lab::ret32();
    const uint32_t e = lab::ret32();
    return (e & 0xFFFFFF00u) | (((r & 3u) == 0u) ? 0u : (((r >> 8) & 0xFFu) | 1u));
}
template <unsigned SLOT> struct Put {
    static uint32_t __fastcall fn(void* stream, void*, uint32_t v) {
        lab::rec(SLOT, stream, v);
        const uint32_t r = lab::ret32();
        if (r & 1u) lab::put32(g_self, 0x60 + 4 * ((r >> 1) % 17), lab::ret32());      // the control changes during the call (0x60 .. 0xA0)
        if (r & 0x100u) g_self[(r & 0x200u) ? 0x88 : 0x8B] = static_cast<uint8_t>(lab::ret32());
        return lab::ret32();                                                           // the real callee returns the stream; only the last one reaches EAX
    }
};
}

LAB_TEST(0x004BF0E0, 262, ZCONTROL_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                   // RET 4
    const Fn original = (Fn)0x004BF0E0;
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&BaseSave);
    cm.mock(0x0042BDC0, (void*)&Put<0x0042BDC0>::fn);
    cm.mock(0x0042BE00, (void*)&Put<0x0042BE00>::fn);
    cm.sites({0x004BF0E9, 0x004BF0FD, 0x004BF108, 0x004BF113, 0x004BF11E, 0x004BF129, 0x004BF134, 0x004BF13F, 0x004BF14D, 0x004BF15B, 0x004BF16B,
              0x004BF17B, 0x004BF189, 0x004BF197, 0x004BF1A5, 0x004BF1B3, 0x004BF1C1, 0x004BF1CF, 0x004BF1DA});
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
        g_self = static_cast<uint8_t*>(self);
        void* const stream = (c.rng.below(8) == 0) ? reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32())) : static_cast<void*>(strm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZCONTROL_vf005(self, nullptr, stream); });
    }
}
