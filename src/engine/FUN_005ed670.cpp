// FUN_005ed670 -- 0x005ED670 -- sound.cpp: shut down / release the sound-engine state of this when its "initialised" byte this+0x2307 is set; then clear the byte.
//
//   uint32_t __thiscall FUN_005ed670(void* this);        // plain RET, no stack argument; ECX read (ESI = this)
//
//   if (this[0x2307] == 0) return entryEax & 0xFFFFFF00;                // `mov al,[..] ; test al,al ; jz`: AL = 0, bits 8..31 are the CALLER's EAX -> entryEax
//   FUN_00628510(this+0x2061); FUN_00619620(this+0x228F); FUN_006199B0(this+0x2227); FUN_0061A020(this+0x2217); FUN_0061A0C0(this+0x21F7); FUN_006286A0(this+0x2045);    // __thiscall, no stack args
//   p = this[0xD];  r = 0;  if (p != 0) r = FUN_005F4400(p);            // cdecl, 1 stack argument, plain RET (ecx unused); its EAX is always fully written
//   this[0xD] = 0;  this[0x2307] = 0;
//   return r;                                                           // EAX = r (the value tested by `jz` is p itself = 0 when not called)
//
// entryEax: the early exit keeps the caller's upper 24 bits. Call order as above. pad: none. No SEH frame, no global. Size 111. Verified in tests/lab/FUN_005ed670.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ed670(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x2307) == 0) return entryEax & 0xFFFFFF00u;
    uint8_t* const b = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00628510, b + 0x2061);
    h2::callThis<uint32_t>(0x00619620, b + 0x228F);
    h2::callThis<uint32_t>(0x006199B0, b + 0x2227);
    h2::callThis<uint32_t>(0x0061A020, b + 0x2217);
    h2::callThis<uint32_t>(0x0061A0C0, b + 0x21F7);
    h2::callThis<uint32_t>(0x006286A0, b + 0x2045);
    const uint32_t p = h2::rd<uint32_t>(self, 0xD);
    uint32_t r = 0;
    if (p != 0) r = h2::callCdecl<uint32_t>(0x005F4400, p);
    h2::wr<uint32_t>(self, 0xD, 0);
    h2::wr<uint8_t>(self, 0x2307, 0);
    return r;
}

} // namespace h2::impl
