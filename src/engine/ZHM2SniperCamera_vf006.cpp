// ZHM2SniperCamera vtable slot 6 -- 0x004F3E20 -- read the object's state from a save game stream (the counterpart of vf005): the ZCAMERA part first, then the sniper-camera fields.
//
//   uint32_t __thiscall ZHM2SniperCamera_vf006(ZHM2SniperCamera* this, ZSaveGame* stream);     // RET 4; RETURNS EAX (callers test AL)
//
// All operator>> calls are __thiscall RET 4, return `this` (= the stream) in EAX and read N bytes from the stream into the pointer argument:
//   0x0042BEA0 (12 bytes), 0x0042BDE0 (4), 0x0042BE20 (1), 0x0042BEE0 (36).
// r0 = 0x00435940(this, stream)                                 (ZCAMERA_vf006, the base-class read)
// if (AL(r0) == 0) return r0;                                   (EAX = the callee's result in full)
// r = >>12(stream, this+0x192);  >>12(r, this+0x19E);   r = >>4(stream, this+0x1AA);  >>4(r, this+0x1AE);   r = >>4(stream, this+0x1B2);  >>4(r, this+0x1B6);   (chained: `this` = the previous result)
// >>4(stream, this+0x1BA);  >>4(stream, this+0x1BE);  >>1(stream, this+0x1C2);
// buf = (uint32_t)stream;                       (the original reads into ITS OWN ARGUMENT SLOT [esp+0x10]: a 4-byte local that holds the stream pointer until the callee overwrites it)
// >>4(stream, &buf);
// this->0x1C3 = 0x00424330(sys->0x98, buf);     (sys = [0x006A8C64], GeomRefToPtr; __thiscall, 1 stack arg; the 4 bytes at +0x1C3 are unaligned)
// >>4(stream, this+0x1E0);  >>4(stream, this+0x1E4);
// o = 0x00424330([[0x006A8C64]+0x98], this->0x1E4);      (the global is read AGAIN, and this->0x1E4 re-read after the call)
// if (o != 0) this->0x1DC = vcall(o, slot 20 (0x50), 0x4B455953);        (EAX of the virtual call stored in full; slot 20 of every class is 0x0043BD10, which writes EAX on all paths)
// 0x005CABF0(this+0x1C7, this->0x1DC);          (re-read after the possible store)
// 0x005CAA20(this+0x1C7, stream);
// >>4(stream, this+0x1E8);  >>4(stream, this+0x1F0);  >>36(stream, this+0x1F4);  >>12(stream, this+0x218);  >>1(stream, this+0x224);  >>36(stream, this+0x225);
// r = >>12(stream, this+0x249);
// return (r & 0xFFFFFF00) | 1;                  (`mov al,1`: bits 8..31 stay what the last call returned)
//
// EAX AUDIT: the stream operators write EAX = ECX on their only path (decomp/lab/0042BDE0.asm, BEA0, BE20, BEE0); 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`, which ends in
//   `xor eax,eax`-equivalent (EAX = 0 from 0x00428400's result) or `mov eax,[eax+0x54]`: full EAX on both paths. Slot 20 of every vtable in data/vtables_raw.json is 0x0043BD10 (full EAX
//   on every path) except ZWINOBJSPRITEHOLDER (0x005AE2D0, returns 0 or [EAX], a camera-key lookup never lands there). 0x00435940 / 0x005CAA20 / 0x005CABF0 results are not returned.
//   The function never returns the caller's entry EAX. R2: the only address of a local given to the game is the 4-byte slot (the original's own argument slot, the callee writes 4 bytes).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read twice, unchecked).
// Verified in the function lab (tests/lab/ZHM2SniperCamera_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2SniperCamera_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t r0 = h2::callThis<uint32_t>(0x00435940, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    {
        const uint32_t r = h2::callThis<uint32_t>(0x0042BEA0, stream, static_cast<void*>(p + 0x192));
        h2::callThis<uint32_t>(0x0042BEA0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), static_cast<void*>(p + 0x19E));
    }
    {
        const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1AA));
        h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), static_cast<void*>(p + 0x1AE));
    }
    {
        const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1B2));
        h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), static_cast<void*>(p + 0x1B6));
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1BA));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1BE));
    h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<void*>(p + 0x1C2));
    uint32_t buf = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(&buf));
    {
        const uint32_t ref = buf;
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        wr<uint32_t>(self, 0x1C3, h2::callThis<uint32_t>(0x00424330, helper, ref));
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1E0));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1E4));
    {
        const uint32_t ref = rd<uint32_t>(self, 0x1E4);
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, ref)));
        if (o != nullptr) wr<uint32_t>(self, 0x1DC, h2::vcall<uint32_t>(o, 20, 0x4B455953u));
    }
    h2::callThis<uint32_t>(0x005CABF0, static_cast<const void*>(p + 0x1C7), rd<uint32_t>(self, 0x1DC));
    h2::callThis<uint32_t>(0x005CAA20, static_cast<const void*>(p + 0x1C7), stream);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1E8));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(p + 0x1F0));
    h2::callThis<uint32_t>(0x0042BEE0, stream, static_cast<void*>(p + 0x1F4));
    h2::callThis<uint32_t>(0x0042BEA0, stream, static_cast<void*>(p + 0x218));
    h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<void*>(p + 0x224));
    h2::callThis<uint32_t>(0x0042BEE0, stream, static_cast<void*>(p + 0x225));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BEA0, stream, static_cast<void*>(p + 0x249));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
