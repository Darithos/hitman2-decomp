// ZCoverBlock vtable slot 129 -- 0x0050F650 -- "move the cover block towards a target": with no object, place it at this+0x31 unless the "locked" byte +0x20 is set; with an object, hand the vector the object
// reports (vf34) to vf128.
//
//   uint32_t __thiscall ZCoverBlock_vf129(ZCoverBlock* this, void* obj, uint32_t a2, uint32_t a3);   // RET 0xC; AL = 1/0 but BITS 8..31 ARE NOT ZERO: see "EAX" below; `entryEax` = the caller's EAX
//
// if (obj == null) {
//     if (this->0x20 == 0) { r = 0x0050FB00(this, this + 0x31);  return (r & 0xFFFFFF00) | 1; }      (0x0050FB00: __thiscall, 1 stack arg, RET 4; `mov al,1` after the call)
//     return (entryEax & 0xFFFFFF00) | 0;                                                              (`mov al,[esi+0x20] ; test al,al ; jnz ..` then `xor al,al`)
// }
// uint32_t v[3] = {0, 0, 0};  obj.vf34(&v);                      (virtual slot 34 = displacement 0x88, __thiscall, 1 stack arg: fills v; result ignored)
// return this.vf128(&v, a2, a3);                                 (virtual slot 128 = displacement 0x200, __thiscall, 3 stack args, RET 12; its EAX is passed through)
//
// EAX AT THE RET (R1), path by path:
//   obj == null, this->0x20 != 0 : NOTHING in the original has written EAX (`mov al,..` / `xor al,al` only touch AL), so bits 8..31 are the CALLER's EAX -> `entryEax & 0xFFFFFF00`
//                                  (the hook stub copies the caller's EAX into EDX for functions whose 2nd parameter is named `entryEax`).
//   obj == null, this->0x20 == 0 : `mov al,1` after the 0x0050FB00 call: bits 8..31 are that call's EAX. Read in the asm: 0x0050FB00 reads no register before writing it and ends with
//                                  `mov eax,[esi]` (vtable) + `call [eax+0x80]` + RET, i.e. its EAX is the vtable-slot-32 result (slot 32 = 0x0043D160 -> tail jump to 0x005BC970 for every
//                                  class), never a function of the EAX it was called with, so a plain call returns the right EAX.
//   obj != null                  : the result of vf128. ZCoverBlock has no subclasses, so the slot target is ZCoverBlock_vf128 (0x0050F6D0); its first instruction touching EAX is
//                                  `mov eax,[edi]` (a full write) and every later write to EAX is a full write or a partial write on top of those, so its EAX never depends on the EAX at the
//                                  call (which in the original is `lea eax,[esp+0xc]` = the address of the local v). A plain vcall that returns the result is exact.
//
// STACK: v is the original's 12-byte local (`sub esp,0xc`); the callee may write the whole 12 bytes (3 floats).
// Verified in the function lab (tests/lab/ZCoverBlock_vf129.cpp), full EAX compared, original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCoverBlock_vf129(void* self, uint32_t entryEax, void* obj, uint32_t a2, uint32_t a3) {
    if (obj == nullptr) {
        if (rd<uint8_t>(self, 0x20) != 0) return entryEax & 0xFFFFFF00u;
        const uint32_t r = h2::callThis<uint32_t>(0x0050FB00, self, static_cast<uint8_t*>(self) + 0x31);
        return (r & 0xFFFFFF00u) | 1u;
    }
    uint32_t v[3] = {0, 0, 0};
    h2::vcall<void>(obj, 34, &v[0]);
    return h2::vcall<uint32_t>(self, 128, &v[0], a2, a3);
}

} // namespace h2::impl
