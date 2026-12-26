// ZLightOverlay_InitFeedBackSprite -- 0x0047AFB0 -- zlightoverlay.cpp: allocate the feedback sprite data of a light overlay: a header record (8 bytes, stored at this+0x88, [hdr] = 1) and a 0x44 byte
// sprite record ([hdr+4]) and fill the sprite record: zeros, 1.0f (0x3F800000), -1 (0xFFFFFFFF) and twice the float this+0x18 (stored at +0x2C and +0x30).
//
//   void* __thiscall ZLightOverlay_InitFeedBackSprite(void* this);    // plain RET, no stack argument; EAX = the sprite record pointer ([[this+0x88]+4], all of EAX)
//
//   hdr = alloc(8) (0x004DFA10, __cdecl, one stack argument, `add esp,8` after both calls) ; [this+0x88] = hdr ; [hdr] = 1 ;
//   spr = alloc(0x44) ; [[this+0x88]+4] = spr ;  p = [[this+0x88]+4] ;
//   [p+0] = [p+4] = [p+8] = 0 ;  [p+0x2C] = 2*[this+0x18] ;  [p+0xC] = [p+0x10] = [p+0x18] = [p+0x24] = 0 ;  [p+0x30] = 2*[this+0x18] ;
//   [p+0x14] = [p+0x1C] = [p+0x20] = [p+0x28] = 1.0f ;  [p+0x34] = [p+0x38] = [p+0x3C] = [p+0x40] = -1 ;  return p ;
//
// The two doublings keep the original x87 sequence (`fld dword [this+0x18] ; fadd st0,st0 ; fstp dword [p+..]`) in a small naked helper (a float load/add/store through the live FPU: the value
// is rounded to float at the store exactly like the original). The fields are re-read through [this+0x88] like the original does (the allocator mock may not alias).
// Verified in the function lab (tests/lab/ZLightOverlay_InitFeedBackSprite.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// fld dword [ecx] ; fadd st0,st0 ; fstp dword [edx]   (fastcall: ECX = source float, EDX = destination)
__declspec(naked) void __fastcall ZLightOverlay_InitFeedBackSprite_Dbl(const void* /*src*/, void* /*dst*/) {
    __asm {
        fld  dword ptr [ecx]
        fadd st(0), st(0)
        fstp dword ptr [edx]
        ret
    }
}
} // namespace

void* __fastcall ZLightOverlay_InitFeedBackSprite(void* self, void* /*edx*/) {
    const uint32_t hdr = h2::callCdecl<uint32_t>(0x004DFA10, 8u);
    h2::wr<uint32_t>(self, 0x88, hdr);
    h2::wr<uint32_t>((void*)(uintptr_t)hdr, 0, 1u);
    const uint32_t spr = h2::callCdecl<uint32_t>(0x004DFA10, 0x44u);
    h2::wr<uint32_t>(h2::rdp(self, 0x88), 4, spr);
    void* p = h2::rdp(h2::rdp(self, 0x88), 4);
    h2::wr<uint32_t>(p, 0, 0u);
    h2::wr<uint32_t>(p, 4, 0u);
    h2::wr<uint32_t>(p, 8, 0u);
    ZLightOverlay_InitFeedBackSprite_Dbl((uint8_t*)self + 0x18, (uint8_t*)p + 0x2C);
    h2::wr<uint32_t>(p, 0xC, 0u);
    h2::wr<uint32_t>(p, 0x10, 0u);
    h2::wr<uint32_t>(p, 0x18, 0u);
    h2::wr<uint32_t>(p, 0x24, 0u);
    ZLightOverlay_InitFeedBackSprite_Dbl((uint8_t*)self + 0x18, (uint8_t*)p + 0x30);
    h2::wr<uint32_t>(p, 0x14, 0x3F800000u);
    h2::wr<uint32_t>(p, 0x1C, 0x3F800000u);
    h2::wr<uint32_t>(p, 0x20, 0x3F800000u);
    h2::wr<uint32_t>(p, 0x28, 0x3F800000u);
    h2::wr<uint32_t>(p, 0x34, 0xFFFFFFFFu);
    h2::wr<uint32_t>(p, 0x38, 0xFFFFFFFFu);
    h2::wr<uint32_t>(p, 0x3C, 0xFFFFFFFFu);
    h2::wr<uint32_t>(p, 0x40, 0xFFFFFFFFu);
    return p;
}

} // namespace h2::impl
