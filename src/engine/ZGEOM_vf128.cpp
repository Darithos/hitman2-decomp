// ZGEOM vtable slot 128 -- 0x0043E930 -- destroy the object block at this->0x1C: free its sub-block, free the block itself, clear this->0x1C.
//
//   uint32_t __thiscall ZGEOM_vf128(ZGEOM* this);                    // plain RET; EAX = the result of the last free call, or the old this->0x1C (see below)
//
// blk = this->0x1C;  blk->0x4->0x4 = 0;                              // no null checks: blk and blk->0x4 are dereferenced (a fault in the original too)
// s = this->0x1C;                                                    // RE-READ: the store above may alias this->0x1C (blk->0x4 == this+0x18) or blk->0x4 (blk->0x4 == blk)
// if (s != 0) {
//     sub = s->0x4;                                                  // also re-read after the store
//     if (sub != 0) { 0x0043E910(sub);  0x004029D0(sub);  s->0x4 = 0; }     // __thiscall (ECX = sub), then __cdecl free(sub)
//     r = 0x004029D0(s);                                             // __cdecl free(s): EAX = its result
//     this->0x1C = 0;  return r;
// }
// this->0x1C = 0;  return blk;                                       // EAX = the first load of this->0x1C
//
// Verified in the function lab (tests/lab/ZGEOM_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf128(void* self, void* /*edx*/) {
    void* const blk = rdp(self, 0x1C);
    wr<uint32_t>(rdp(blk, 4), 4, 0u);
    void* const s = rdp(self, 0x1C);
    if (s != nullptr) {
        void* const sub = rdp(s, 4);
        if (sub != nullptr) {
            h2::callThis<uint32_t>(0x0043E910, sub);
            h2::callCdecl<uint32_t>(0x004029D0, sub);
            wr<uint32_t>(s, 4, 0u);
        }
        const uint32_t r = h2::callCdecl<uint32_t>(0x004029D0, s);
        wr<uint32_t>(self, 0x1C, 0u);
        return r;
    }
    wr<uint32_t>(self, 0x1C, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk));
}

} // namespace h2::impl
