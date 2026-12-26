// CQuadtree_SetOrigin -- 0x005C78B0 -- CQuadtree::SetOrigin(float* vOrigin): copy three floats (as raw dwords) into the origin at this+0x21 (an unaligned field).
//
//   uint32_t __thiscall CQuadtree_SetOrigin(void* this, const uint32_t* vOrigin);     // RET 4; only caller 0x00456A8C (CreateDynamicTrees: `push &vec ; mov ecx,[esi+0x71] ; call`)
//
//   [this+0x21] = v[0] ; [this+0x25] = v[1] ; [this+0x29] = v[2] ;      // `mov` of dwords (no FLD): bit-exact copies, loaded and stored in this order (source and field may overlap)
//   return v[2] ;                                                        // EAX = the last dword loaded (`mov eax,[eax+8]`), all of EAX
//
// Verified in the function lab (tests/lab/CQuadtree_SetOrigin.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CQuadtree_SetOrigin(void* self, void* /*edx*/, const void* v) {
    const uint32_t x = h2::rd<uint32_t>(v, 0);
    h2::wr<uint32_t>(self, 0x21, x);
    const uint32_t y = h2::rd<uint32_t>(v, 4);
    h2::wr<uint32_t>(self, 0x25, y);
    const uint32_t z = h2::rd<uint32_t>(v, 8);
    h2::wr<uint32_t>(self, 0x29, z);
    return z;
}

} // namespace h2::impl
