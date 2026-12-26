// ZScrollArea vtable slot 6 -- 0x004C1A80 -- load the scroll area from a save stream: ZCONTROL base read, then (if it succeeded) the area's own fields.
//
//   uint32_t __thiscall ZScrollArea_vf006(ZScrollArea* this, ZLoadGame* stream);            // RET 4; EAX depends on the path, see below
//
// r = callThis(0x004BF1F0, this, stream);                  // ZCONTROL_vf006 (__thiscall, 1 stack arg, RET 4); only AL is tested
// if (AL(r) == 0) return r;                                // EAX = the full base result (AL == 0)
// int tmp;                                                 // the original reuses its own ARGUMENT slot ([esp+0xC]) as the out variable; a local int is equivalent (the callee writes 4 bytes)
// stream >> &tmp;  this->0xA4 = GeomRefToPtr(sys->0x98, tmp)    // 0x0042BDE0(stream, &tmp); 0x00424330(helper, tmp) (__thiscall, 1 stack arg); the result is stored with a full dword
// stream >> &tmp;  this->0xA8 = GeomRefToPtr(sys->0x98, tmp)    // g_pSysInterface (0x006A8C64) is a pointer read UNCHECKED and re-read before EACH of the two calls
// stream >> (int*)(this + 0xAC)                            // 0x0042BDE0
// stream->vtbl[6](this + 0xB0, 8)                          // virtual read(ptr, 8 bytes), `call [edx+0x18]`
// stream >> (int*)(this + 0xB8)                            // 0x0042BDE0
// stream >> (bool*)(this + 0xBC)                           // 0x0042BE20(stream, this + 0xBC)
// return (lastResult & 0xFFFFFF00) | 1;                    // `mov al,1` after the last call: bits 8..31 are the result of that call
//
// EAX AT THE RET: success path = (result of 0x0042BE20 & 0xFFFFFF00) | 1; 0x0042BE20 ends in `mov eax,esi` (the stream), the lab mock returns a random full EAX and the version passes
// its upper 24 bits through. Failure path = the base result untouched. No callee returns the caller's EAX: 0x004BF1F0 -> 0x0043F130 -> 0x0043BC30 always ends in `mov al,1` on an EAX that
// depends only on the object / the stream (the AL == 0 path cannot happen in practice, but is reproduced); 0x0042BDE0 / 0x0042BE20 end in `mov eax,esi`. The result of 0x00424330 (a thunk
// `mov ecx,[ecx+4]; jmp 0x00428470`) is stored whole into this->0xA4 / 0xA8, never returned.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZScrollArea_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004BF1F0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    uint8_t* const base = static_cast<uint8_t*>(self);
    uint32_t tmp[1];
    h2::callThis<uint32_t>(0x0042BDE0, stream, &tmp[0]);
    {
        const uint32_t v = tmp[0];
        wr<uint32_t>(self, 0xA4, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, &tmp[0]);
    {
        const uint32_t v = tmp[0];
        wr<uint32_t>(self, 0xA8, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0xAC);
    h2::vcall<uint32_t>(stream, 6, base + 0xB0, 8u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0xB8);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xBC);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
