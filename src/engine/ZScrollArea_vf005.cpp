// ZScrollArea vtable slot 5 -- 0x004C19E0 -- serialize the scroll area to a save stream: ZCONTROL base write, then (if it succeeded) the area's own fields.
//
//   uint32_t __thiscall ZScrollArea_vf005(ZScrollArea* this, ZSaveGame* stream);            // RET 4; EAX depends on the path, see below
//
// r = callThis(0x004BF0E0, this, stream);                  // ZCONTROL_vf005 (__thiscall, 1 stack arg, RET 4); only AL is tested
// if (AL(r) == 0) return r;                                // EAX = the full base result (AL == 0)
// sys = [0x006A8C64];                                      // g_pSysInterface (global POINTER, read UNCHECKED, read TWICE: once per GeomPtrToRef)
// stream << GeomPtrToRef(sys->0x98, this->0xA4)            // 0x00424310(helper, v) (__thiscall, 1 stack arg); 0x0042BDC0(stream, ref)
// stream << GeomPtrToRef(sys->0x98, this->0xA8)            // the global is re-loaded between the two (and this->0xA8 is read before the re-load)
// stream << this->0xAC                                     // 0x0042BDC0
// stream->vtbl[4](this + 0xB0, 8)                          // virtual write(ptr, 8 bytes), `call [edx+0x10]`, stream vtable re-read after the previous call
// stream << this->0xB8                                     // 0x0042BDC0
// stream << (bool)(uint8_t)this->0xBC                      // 0x0042BE00(stream, zero-extended byte)
// return (lastResult & 0xFFFFFF00) | 1;                    // `mov al,1` after the last call: bits 8..31 are the result of that call
//
// EAX AT THE RET: success path = (result of 0x0042BE00 & 0xFFFFFF00) | 1; 0x0042BE00 ends in `mov eax,esi` (the stream), the lab mock returns a random full EAX and the version passes its
// upper 24 bits through. Failure path = the base result untouched. No callee returns the caller's EAX: 0x004BF0E0 -> 0x0043F0B0 -> 0x0043BBF0 always ends in `mov al,1` on an EAX that depends
// only on the object / the stream (the AL == 0 path cannot happen in practice, but is reproduced); 0x0042BDC0 / 0x0042BE00 end in `mov eax,esi`. The results of 0x00424310 (a thunk
// `mov ecx,[ecx+4]; jmp 0x004283E0`) only feed an argument, never EAX.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZScrollArea_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004BF0E0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t a4 = rd<uint32_t>(self, 0xA4);
    const uint32_t ref1 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), a4);
    h2::callThis<uint32_t>(0x0042BDC0, stream, ref1);
    const uint32_t a8 = rd<uint32_t>(self, 0xA8);
    const uint32_t ref2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), a8);
    h2::callThis<uint32_t>(0x0042BDC0, stream, ref2);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xAC));
    h2::vcall<uint32_t>(stream, 4, static_cast<uint8_t*>(self) + 0xB0, 8u);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xB8));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0xBC)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
