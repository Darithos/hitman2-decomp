// ZMaterialDesc vtable slot 111 -- 0x004458E0 -- copy 10 dwords from the argument object when its descriptor has type 0x2000F0, then tail-call the virtual slot 19.
//
//   uint32_t __thiscall ZMaterialDesc_vf111(ZMaterialDesc* this, void* src);   // RET 4 (the jump target's RET 4); EAX = the EAX of 0x0043C870 (= of this->vtable[19](src))
//
//   eax = src
//   if (*(uint32_t*)(*(uint32_t*)(src + 0xC) + 0x23) == 0x2000F0) {            // the type id of src's descriptor (unaligned dword)
//       this[0x18] = src[0x18]; this[0x1C] = src[0x1C]; this[0x20] = src[0x20]; this[0x3C] = src[0x3C]; this[0x30] = src[0x30]; this[0x38] = src[0x38];
//       this[0x34] = src[0x34]; this[0x24] = src[0x24]; this[0x28] = src[0x28]; this[0x2C] = src[0x2C];     // (all dwords, in exactly this order, read then write, one at a time)
//   }
//   [esp+4] = src ; jmp 0x0043C870          (TAIL CALL, ECX = this untouched; 0x0043C870 = `mov eax,[ecx]; jmp [eax+0x4C]` = virtual slot 19, 1 stack argument)
//   return callThis(0x0043C870, this, src);
//
// EAX AT THE RET: 0x0043C870 writes EAX first (`mov eax,[ecx]`) and is the real code in the game, so whatever slot 19 does with that EAX happens exactly as in the original (in the original EAX
// at the jump is `src`, but 0x0043C870 overwrites it at once): no entryEax needed. Slot 19 of ZMaterialDesc is 0x0043BEA0 (RET 4), the only other slot-19 target in the game is 0x005AE2A0.
// The copy keeps the original's read/write interleaving, which matters when `this` and `src` overlap.
// Verified in the function lab (tests/lab/ZMaterialDesc_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMaterialDesc_vf111(void* self, void* /*edx*/, void* src) {
    const void* desc = rdp(src, 0xc);
    if (rd<uint32_t>(desc, 0x23) == 0x002000F0u) {
        wr<uint32_t>(self, 0x18, rd<uint32_t>(src, 0x18));
        wr<uint32_t>(self, 0x1c, rd<uint32_t>(src, 0x1c));
        wr<uint32_t>(self, 0x20, rd<uint32_t>(src, 0x20));
        wr<uint32_t>(self, 0x3c, rd<uint32_t>(src, 0x3c));
        wr<uint32_t>(self, 0x30, rd<uint32_t>(src, 0x30));
        wr<uint32_t>(self, 0x38, rd<uint32_t>(src, 0x38));
        wr<uint32_t>(self, 0x34, rd<uint32_t>(src, 0x34));
        wr<uint32_t>(self, 0x24, rd<uint32_t>(src, 0x24));
        wr<uint32_t>(self, 0x28, rd<uint32_t>(src, 0x28));
        wr<uint32_t>(self, 0x2c, rd<uint32_t>(src, 0x2c));
    }
    return h2::callThis<uint32_t>(0x0043C870, self, src);
}

} // namespace h2::impl
