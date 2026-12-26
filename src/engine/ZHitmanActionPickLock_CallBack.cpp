// ZHitmanActionPickLock_CallBack -- 0x00526860 -- CallBack of ZHitmanActionPickLock (vtable slot, data xref 0x006593F8): when this+0x14 == 1 send the pick-lock request (0x00526910) and store the result
// code 2 or 1 into hitman+0x1136 (2 when the byte hitman+0x1135 is non-zero); for any other state call this->vf7 (+0x1C). Returns "false" in AL.
//
//   uint32_t __thiscall ZHitmanActionPickLock_CallBack(void* this);   // plain RET, no stack argument; EAX = (r & 0xFFFFFF00) on every path (`xor al,al`), r = the EAX the last call left
//
//   if (this[+0x14] == 1) {
//       r = 0x00526910(this);                              // SendPickLockRequest: __thiscall (ECX = this), plain RET (129 bytes); its EAX is its own (the entry EAX is dead: `mov eax,[esi+0xc]` first)
//       hm = this[+0xC];
//       hm[+0x1136] (unaligned dword) = (hm[+0x1135] != 0) ? 2 : 1;
//   } else r = this->vf7();                                // call [vt+0x1C], no argument; EAX at the call = the vtable pointer (`mov eax,[esi]`)
//   return r & 0xFFFFFF00;                                 // `xor al,al`
//
// Callee-EAX: the virtual call's result reaches EAX (bits 8..31) and the receiver is `this` of a class whose slot 7 may return without writing EAX: the call goes through a naked preload thunk (EAX = the
// vtable pointer). 0x00526910 ends in a virtual call whose EAX is its own, never the caller's EAX, so a plain call is exact. No direct caller (vtable slot only): convention from the asm.
// The PS2 twin (ZHitmanActionPickLock::CallBack) reads the same: `if (this[0x14]==1) { SendPickLockRequest(this); hm->[0x11f8] = hm->[0x11f4] ? 2 : 1 } else this->vf(+0x20)()` (field offsets differ on PS2).
// Verified in the function lab (tests/lab/ZHitmanActionPickLock_CallBack.cpp): naked EAX pass-through mock on slot 7, all three paths, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x1C]                      (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall PickLockCB_Call1c(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x1C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionPickLock_CallBack(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x14) != 1u) return PickLockCB_Call1c(self) & 0xFFFFFF00u;
    const uint32_t r = h2::callThis<uint32_t>(0x00526910, self);
    void* const hm = h2::rdp(self, 0x0C);
    if (h2::rd<uint8_t>(hm, 0x1135) != 0) h2::wr<uint32_t>(hm, 0x1136, 2u);
    else h2::wr<uint32_t>(hm, 0x1136, 1u);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
