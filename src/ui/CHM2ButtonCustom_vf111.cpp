// CHM2ButtonCustom vtable slot 111 -- 0x00534770 -- copy from another object: the CHM2Button part (0x00534330), then, if `src` is a CHM2ButtonCustom-kind
// (type 0x0010042D), the five dwords this+0xC4 .. this+0xD4.
//
//   uint32_t __thiscall CHM2ButtonCustom_vf111(CHM2ButtonCustom* this, CHM2ButtonCustom* src);     // RET 4
//
// 1. callThis(0x00534330, this, src)                       (CHM2Button_vf111, RET 4; result ignored)
// 2. r = src->vf115(0x0010042D)                            (vtable re-read from src AFTER step 1; slot 0x1CC/4 = 115, RET 4 = IsKindOf)
// 3. if (AL(r) == 0) return r;                             (only AL is tested; the original leaves the full EAX of the virtual call)
// 4. for off in {0xC4, 0xC8, 0xCC, 0xD0, 0xD4}: this[off] = src[off]    (one dword at a time: load, store, load, store...; each source dword is read AFTER the
//                                                          virtual call and right before its own store, so overlapping objects behave as in the original)
//    return the dword read from src+0xCC (`mov eax,[esi+0xCC]` is the last write to EAX; the later copies use ECX/EDX).
// The slot-115 target is 0x0043E880 in all known vtables; it writes EAX before it can leave the caller's, so the vcall result never depends on the EAX at the
// call. Verified in the function lab (tests/lab/CHM2ButtonCustom_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2ButtonCustom_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x00534330, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x0010042Du);
    if ((r & 0xFFu) == 0) return r;
    wr<uint32_t>(self, 0xC4, rd<uint32_t>(src, 0xC4));
    wr<uint32_t>(self, 0xC8, rd<uint32_t>(src, 0xC8));
    const uint32_t v = rd<uint32_t>(src, 0xCC);
    wr<uint32_t>(self, 0xCC, v);
    wr<uint32_t>(self, 0xD0, rd<uint32_t>(src, 0xD0));
    wr<uint32_t>(self, 0xD4, rd<uint32_t>(src, 0xD4));
    return v;
}

} // namespace h2::impl
