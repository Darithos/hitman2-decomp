// FUN_005b9b60 -- 0x005B9B60 -- iozip.cpp: repack a 4-channel pixel word through four mask/shift descriptors (a pixel-format converter; the exact purpose is not established).
//
//   uint32_t __thiscall FUN_005b9b60(void* this, uint32_t pixel, uint8_t invertAlpha);     // RET 8; EAX = the packed value, a full dword (`lea eax,[edx+ebx]; add eax,edi; add eax,esi`)
//
// Four channels, each described by a mask [this+0x00/04/08/0C] and four shift counts at +0x10.., +0x20.., +0x40.., +0x50.. (channel k uses offsets 4k):
//   ch(k) = ((((pixel & mask_k) >> s1_k) << s2_k) >> s3_k) << s4_k           // s1 = [this+0x10+4k], s2 = [this+0x20+4k], s3 = [this+0x50+4k], s4 = [this+0x40+4k]; counts are used mod 32 (x86 CL)
//   channel 3 (mask [this+0xC], shifts +0x1C, +0x2C, +0x5C, +0x4C): when the byte argument is non-zero its intermediate (>> s1, << s2) value v is replaced by 0xFF - v before the
//   last two shifts (alpha inversion).
//   return ch0 + ch1 + ch2 + ch3
// Convention from the asm: ECX read first (`mov eax,ecx`), two stack arguments (the second one only its low byte is tested), `ret 8`. Verified in the function lab
// (tests/lab/FUN_005b9b60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t FUN_005b9b60_Sh(uint32_t v, uint32_t n) { return v >> (n & 31u); }
inline uint32_t FUN_005b9b60_Sl(uint32_t v, uint32_t n) { return v << (n & 31u); }
} // namespace

uint32_t __fastcall FUN_005b9b60(void* self, void* /*edx*/, uint32_t pixel, uint32_t invertAlpha) {
    uint32_t c0 = h2::rd<uint32_t>(self, 0x00) & pixel;
    c0 = FUN_005b9b60_Sh(c0, h2::rd<uint32_t>(self, 0x10));
    c0 = FUN_005b9b60_Sl(c0, h2::rd<uint32_t>(self, 0x20));
    c0 = FUN_005b9b60_Sh(c0, h2::rd<uint32_t>(self, 0x50));
    c0 = FUN_005b9b60_Sl(c0, h2::rd<uint32_t>(self, 0x40));
    uint32_t c1 = h2::rd<uint32_t>(self, 0x04) & pixel;
    c1 = FUN_005b9b60_Sh(c1, h2::rd<uint32_t>(self, 0x14));
    c1 = FUN_005b9b60_Sl(c1, h2::rd<uint32_t>(self, 0x24));
    c1 = FUN_005b9b60_Sh(c1, h2::rd<uint32_t>(self, 0x54));
    c1 = FUN_005b9b60_Sl(c1, h2::rd<uint32_t>(self, 0x44));
    uint32_t c2 = h2::rd<uint32_t>(self, 0x08) & pixel;
    c2 = FUN_005b9b60_Sh(c2, h2::rd<uint32_t>(self, 0x18));
    c2 = FUN_005b9b60_Sl(c2, h2::rd<uint32_t>(self, 0x28));
    c2 = FUN_005b9b60_Sh(c2, h2::rd<uint32_t>(self, 0x58));
    c2 = FUN_005b9b60_Sl(c2, h2::rd<uint32_t>(self, 0x48));
    uint32_t c3 = h2::rd<uint32_t>(self, 0x0C) & pixel;
    c3 = FUN_005b9b60_Sh(c3, h2::rd<uint32_t>(self, 0x1C));
    c3 = FUN_005b9b60_Sl(c3, h2::rd<uint32_t>(self, 0x2C));
    if ((invertAlpha & 0xFFu) != 0u) c3 = 0xFFu - c3;
    c3 = FUN_005b9b60_Sh(c3, h2::rd<uint32_t>(self, 0x5C));
    c3 = FUN_005b9b60_Sl(c3, h2::rd<uint32_t>(self, 0x4C));
    return c3 + c2 + c1 + c0;
}

} // namespace h2::impl
