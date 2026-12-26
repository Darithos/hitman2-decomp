// ZScrollArea vtable slot 82 -- 0x004C1B30 -- run the base handler 0x004BF0B0, then call virtual slot 48 (+0xC0) of this with the argument 1.
//
//   uint32_t __thiscall ZScrollArea_vf082(ZScrollArea* this);                      // plain RET; EAX = the result of the slot-48 call, see below
//
// 0x004BF0B0(this)                       (__thiscall, no stack args, plain RET = ZCONTROL_vf082; result ignored: the next instruction overwrites EAX)
// return this->vtable[48](this, 1);      (RET 4; the vtable is RE-READ after the 0x004BF0B0 call, that call may change this->0)
//
// EAX AT THE RET (callee-EAX rule): the slot-48 method is the result that stays in EAX. In ZScrollArea's vtable (0x00651640) slot 48 is 0x004C20B0 (ZScrollArea_vf048, RET 4), which itself
// ends in virtual calls (slots 207/208 of the same object, which in turn end in virtual calls on loaded pointers), and ZScrollArea is the only class holding this function. A virtual
// method that returns without writing EAX hands back the EAX it was CALLED with, and in the original that is `mov eax,[esi]` = the vtable pointer. A plain C++ vcall returns whatever the
// compiler had in EAX, so the call goes through a naked thunk (ZScrollArea_vf082_CallThisEax1) that loads ECX, EAX (= the vtable pointer) and the stack argument exactly like the original.
//
// Verified in the function lab (tests/lab/ZScrollArea_vf082.cpp), full EAX compared; the slot-48 mock is a naked EAX pass-through that sometimes returns without writing EAX,
// sometimes writes only AL, sometimes a full EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZScrollArea_vf082_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn      (the push moved ESP by 4)
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZScrollArea_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004BF0B0, self);
    const uint32_t vt = rd<uint32_t>(self, 0);                                               // mov eax,[esi]: read AFTER the call; it is also the EAX at the next call
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC0);
    return ZScrollArea_vf082_CallThisEax1(fn, u32(self), vt, 1u);
}

} // namespace h2::impl
