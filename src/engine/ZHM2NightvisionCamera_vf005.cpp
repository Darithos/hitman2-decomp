// ZHM2NightvisionCamera vtable slot 5 -- 0x004EF030 -- write the camera state to a save game stream: the ZCAMERA part first, then three 4-byte blocks of the object and the geometry reference of this->0x197.
//
//   uint32_t __thiscall ZHM2NightvisionCamera_vf005(ZHM2NightvisionCamera* this, ZSaveGame* stream);     // RET 4; RETURNS EAX (callers test AL, see below)
//
// r0 = 0x00435730(this, stream)                          (__thiscall, RET 4: ZCAMERA_vf005, the base-class write)
// if (AL(r0) == 0) return r0;                            (EAX = the callee's result in full; `test al,al; jnz` then `pop; pop; ret 4`)
// stream.vf4(this + 0x19B, 4);  stream.vf4(this + 0x19F, 4);  stream.vf4(this + 0x1A3, 4);       (vtable +0x10, __thiscall, RET 8: raw write (pointer, byte count); the vtable is read before each call)
// id = 0x00424310(sys->0x98 /*ECX*/, this->0x197);       (GeomPtrToRef: __thiscall, 1 stack arg, writes the whole EAX on every path: 0x004283E0 / 0x00428370 end in mov/xor eax)
// r5 = 0x0042BDC0(stream, id);                           (operator<<(int): __thiscall, RET 4, returns its `this`)
// return (r5 & 0xFFFFFF00) | 1;                          (`mov al,1`: only AL is written, bits 8..31 stay what 0x0042BDC0 returned)
//
// EAX AUDIT: the early exit returns r0 in full; the entry EAX of this function does not reach it: 0x00435730 never hands the EAX it is entered with back (its own exits are `mov al,1` after a
// 0x0042BDC0 call, which writes EAX = ECX, and the exit after 0x0043BBF0; same analysis as src/engine/ZHM2BinocularCamera_vf005.cpp), so a plain call is exact and no entryEax is needed. The result of the
// vtable-4 calls is overwritten before any use; 0x0042BDC0 writes EAX = ECX unconditionally.
// Global read: 0x006A8C64 (pointer, unchecked). Verified in the function lab (tests/lab/ZHM2NightvisionCamera_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2NightvisionCamera_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x00435730, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(stream, 4, p + 0x19B, 4u);
    h2::vcall<uint32_t>(stream, 4, p + 0x19F, 4u);
    h2::vcall<uint32_t>(stream, 4, p + 0x1A3, 4u);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x197);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, helper, ref);
    const uint32_t r5 = h2::callThis<uint32_t>(0x0042BDC0, stream, id);
    return (r5 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
