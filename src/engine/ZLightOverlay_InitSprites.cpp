// ZLightOverlay_InitSprites -- 0x0047AF80 -- create the light overlay's sprites: the feedback sprite (0x0047AFB0), then six flares (0x0047B030), one per 12-byte element at this+0x28,
// each flare's handle stored into the pointer array at this+0x70. PS2 `ZLightOverlay::InitSprites()` (zlightoverlay.cpp).
//
//   uint32_t __thiscall ZLightOverlay_InitSprites(void* this);         // plain RET, no stack argument; EAX = the result of the LAST 0x0047B030 call (all of EAX)
//
//   0x0047AFB0(this);                                  // InitFeedBackSprite: __thiscall, no stack argument, plain RET (its result is dead: EAX is overwritten by the next call)
//   for (i = 0; i < 6; ++i) { r = 0x0047B030(this, this + 0x28 + 12*i);   // InitFlare: __thiscall, ONE stack argument (RET 4); `push edi ; mov ecx,ebx ; call`
//                             [this + 0x70 + 4*i] = r; }
//   return r;                                          // nothing touches EAX after the last `mov [esi],eax`
//
// Callee-EAX: 0x0047B030 writes all of EAX on both of its paths (`xor eax,eax ; ret 4` and `mov eax,esi ; ret 4`), so no preload thunk. The callee takes ECX = this (it is
// logged by the lab mock). Callers: 0x0047AF6F (Load: `mov ecx,esi ; call`) and the `jmp 0x0047AF80` thunk at 0x0047AF50. The PS2 twin has the same shape.
// Verified in the function lab (tests/lab/ZLightOverlay_InitSprites.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLightOverlay_InitSprites(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0047AFB0, self);
    uint32_t r = 0;
    for (unsigned i = 0; i < 6; ++i) {
        const void* flare = static_cast<const uint8_t*>(self) + 0x28 + 0xC * i;
        r = h2::callThis<uint32_t>(0x0047B030, self, flare);
        h2::wr<uint32_t>(self, 0x70 + 4 * i, r);
    }
    return r;
}

} // namespace h2::impl
