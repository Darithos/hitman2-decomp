// ZHM2SniperCamera vtable slot 5 -- 0x004F3CC0 -- write the object's state to a save game stream: the ZCAMERA part first, then the sniper-camera fields.
//
//   uint32_t __thiscall ZHM2SniperCamera_vf005(ZHM2SniperCamera* this, ZSaveGame* stream);     // RET 4; RETURNS EAX (callers test AL)
//
// All operator<< calls are __thiscall RET 4 and return `this` (= the stream) in EAX:
//   0x0042BE80 / 0x0042BEC0 (stream, float*)  (12 / 36 bytes),  0x0042BDC0 (stream, int),  0x0042BE00 (stream, bool as a zero-extended byte).
// r0 = 0x00435730(this, stream)                                 (ZCAMERA_vf005, the base-class write)
// if (AL(r0) == 0) return r0;                                   (EAX = the callee's result in full)
// r = 0x0042BE80(stream, this+0x192);  0x0042BE80(r, this+0x19E);                  (chained: the second call's `this` is the first one's result)
// a = this->0x1AE; b = this->0x1AA;  (both read before the first call)  r = 0x0042BDC0(stream, b);  0x0042BDC0(r, a);
// c = this->0x1B6; d = this->0x1B2;  (same)                             r = 0x0042BDC0(stream, d);  0x0042BDC0(r, c);
// 0x0042BDC0(stream, this->0x1BA);  0x0042BDC0(stream, this->0x1BE);
// 0x0042BE00(stream, (uint32_t)this->0x1C2 /*byte*/);
// 0x0042BDC0(stream, 0x00424310(sys->0x98, this->0x1C3 /*unaligned dword*/));    (sys = [0x006A8C64], GeomPtrToRef; __thiscall, 1 stack arg)
// 0x0042BDC0(stream, this->0x1E0);  0x0042BDC0(stream, this->0x1E4);
// 0x005CA9D0(this+0x1C7, stream);                                                  (result ignored: EAX is overwritten by the next stream call)
// 0x0042BDC0(stream, this->0x1E8);  0x0042BDC0(stream, this->0x1F0);
// 0x0042BEC0(stream, this+0x1F4);  0x0042BE80(stream, this+0x218);  0x0042BE00(stream, (uint32_t)this->0x224 /*byte*/);  0x0042BEC0(stream, this+0x225);
// r5 = 0x0042BE80(stream, this+0x249);
// return (r5 & 0xFFFFFF00) | 1;                                 (`mov al,1`: only AL is written, bits 8..31 stay what the last call returned)
//
// Global read: 0x006A8C64 (g_pSysInterface, pointer, once, unchecked).
// EAX AUDIT: the stream operators 0x0042BDC0/BE00/BE80/BEC0 all write EAX = ECX (`mov eax,esi`) on their only path (decomp/lab/*.asm), so no preload thunk is needed and the
//   chained calls use the real result. 0x00424310 = `mov ecx,[ecx+4]; jmp 0x004283E0`: 0x004283E0 returns 0 (EAX loaded, tested) or tail-jumps to 0x00428370, which writes the full
//   EAX on every path (xor eax,eax / mov eax,ebx): the value pushed for the stream call is the callee's full result. 0x00435730 ends in `mov al,1` after a stream call, so the
//   early exit returns its result unchanged (as in ZHM2BinocularCamera_vf005). 0x005CA9D0's result is not returned. The function never returns the caller's entry EAX.
// Verified in the function lab (tests/lab/ZHM2SniperCamera_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZHM2SniperCamera_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t r0 = h2::callThis<uint32_t>(0x00435730, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    {
        const uint32_t r = h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<const void*>(p + 0x192));
        h2::callThis<uint32_t>(0x0042BE80, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), static_cast<const void*>(p + 0x19E));
    }
    {
        const uint32_t a = rd<uint32_t>(self, 0x1AE);
        const uint32_t b = rd<uint32_t>(self, 0x1AA);
        const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, b);
        h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), a);
    }
    {
        const uint32_t c = rd<uint32_t>(self, 0x1B6);
        const uint32_t d = rd<uint32_t>(self, 0x1B2);
        const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, d);
        h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), c);
    }
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1BA));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1BE));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x1C2)));
    {
        const uint32_t ref = rd<uint32_t>(self, 0x1C3);
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t v = h2::callThis<uint32_t>(0x00424310, helper, ref);
        h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    }
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1E0));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1E4));
    h2::callThis<uint32_t>(0x005CA9D0, static_cast<const void*>(p + 0x1C7), stream);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1E8));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1F0));
    h2::callThis<uint32_t>(0x0042BEC0, stream, static_cast<const void*>(p + 0x1F4));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<const void*>(p + 0x218));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x224)));
    h2::callThis<uint32_t>(0x0042BEC0, stream, static_cast<const void*>(p + 0x225));
    const uint32_t r5 = h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<const void*>(p + 0x249));
    return (r5 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
