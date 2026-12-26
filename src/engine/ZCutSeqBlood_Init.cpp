// ZCutSeqBlood::Init -- 0x00497200 -- vtable slot 134 (vtable 0x0064C5F0): if the target object's flag word has bit 10 clear, call the target's virtual slot 48 with 1.
//
//   uint32_t __thiscall ZCutSeqBlood_Init(ZCutSeqBlood* this, uint32_t geom, uint32_t stream);   // RET 8; neither argument is used
//
//   obj = [this+0x6E];  p = [obj+8];                   // ECX = obj, EAX = p
//   if ((([p+0x3C] >> 10) & 1) == 0) return obj->vf48(1);   // call [vt+0xC0], one stack argument (the slot targets of every class are RET 4: 0x0043D200 thunk, 0x004B9640, 0x004BF610, ...)
//   return p;                                              // EAX AT THE RET on the skipped path: `mov eax,[ecx+8]` is the last write of EAX
//   (`shr edx,0xA ; not dl ; test dl,1` = bit 10 of the word is clear)
// EAX at the virtual call is the vtable pointer (`mov eax,[ecx]`); the receiver is a LOADED pointer (any class), a slot target may return without writing EAX, so the call goes through a
// naked thunk that loads EAX/ECX like the original and the lab mock sometimes returns its entry EAX.
// Only a vtable reference (no direct caller). PS2 twin: ZCutSeqBlood::Init (same shape; the PS2 offset 0x70 for [this+...] is PS2 layout, the PC asm says 0x6E).
// Verified in the function lab (tests/lab/ZCutSeqBlood_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax+0xC0]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZCutSeqBlood_Init_Vf48(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax + 0C0h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZCutSeqBlood_Init(void* self, void* /*edx*/, uint32_t /*geom*/, uint32_t /*stream*/) {
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t p = h2::rd<uint32_t>(obj, 8);
    const uint32_t flags = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0x3C);
    if ((flags & 0x400u) == 0u) {
        return ZCutSeqBlood_Init_Vf48(obj);
    }
    return p;
}

} // namespace h2::impl
