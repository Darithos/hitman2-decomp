// FUN_005e7b10 -- 0x005E7B10 -- vm_image_info.cpp: set up the section pointers of a script image view from an image header. Pure address arithmetic, no calls, no globals.
//
//   uint32_t __thiscall FUN_005e7b10(void* this, uint32_t img);      // RET 4; ECX = this; EAX = img (the first load `mov eax,[esp+4]` stays in EAX to the end)
//
//   [this+0]=[img+4]; [this+4]=[img+8]; [this+8]=[img+0xC]; [this+0xC]=[img+0x10];  e = [img+0x18];
//   n = [this+4] (re-read), m = [this+0xC] (re-read after the stores);
//   [this+0x14]=img+0x1C; [this+0x18]=img+0x1C+4n; [this+0x1C]=img+0x1C+8n; [this+0x20]=img+0x1C+4(m+2n);
//   [this+0x24]=img+0x1C+4m+10n; [this+0x2C]=img+0xE(n+2)+4m; [this+0x28]=img+0x1C+4(n+m+2n); [this+0x30]=img+0xE(n+2)+4m+e;
//   (all 32-bit wrap-around arithmetic; the stores happen in the order above)
//
// Verified in the function lab (tests/lab/FUN_005e7b10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7b10(void* self, void* /*edx*/, uint32_t img) {
    const void* const p = reinterpret_cast<const void*>(static_cast<uintptr_t>(img));
    h2::wr<uint32_t>(self, 0x0, h2::rd<uint32_t>(p, 0x4));
    h2::wr<uint32_t>(self, 0x4, h2::rd<uint32_t>(p, 0x8));
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(p, 0xc));
    h2::wr<uint32_t>(self, 0xc, h2::rd<uint32_t>(p, 0x10));
    const uint32_t e = h2::rd<uint32_t>(p, 0x18);
    h2::wr<uint32_t>(self, 0x14, img + 0x1c);
    const uint32_t n = h2::rd<uint32_t>(self, 0x4);
    h2::wr<uint32_t>(self, 0x18, img + n * 4u + 0x1c);
    h2::wr<uint32_t>(self, 0x1c, img + n * 8u + 0x1c);
    const uint32_t m = h2::rd<uint32_t>(self, 0xc);
    h2::wr<uint32_t>(self, 0x20, img + (m + n * 2u) * 4u + 0x1c);
    h2::wr<uint32_t>(self, 0x24, img + n * 10u + m * 4u + 0x1c);
    const uint32_t t = (n + 2u) * 0xeu + m * 4u;
    h2::wr<uint32_t>(self, 0x2c, t + img);
    h2::wr<uint32_t>(self, 0x28, img + (n + (m + n * 2u)) * 4u + 0x1c);
    h2::wr<uint32_t>(self, 0x30, t + e + img);
    return img;
}

} // namespace h2::impl
