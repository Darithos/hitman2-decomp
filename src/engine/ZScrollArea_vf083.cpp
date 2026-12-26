// ZScrollArea vtable slot 83 -- 0x004C1B50 -- run the base handler 0x004BF300, then call virtual slot 216 (+0x360) of this with the dword at this+0xA4.
//
//   uint32_t __thiscall ZScrollArea_vf083(ZScrollArea* this);                      // plain RET; EAX = the result of the slot-216 call, see below
//
// 0x004BF300(this)                                   (__thiscall, no stack args, plain RET = ZCONTROL_vf083; result ignored)
// return this->vtable[216](this, this->0xA4);        (RET 4; both this->0xA4 and the vtable pointer are read AFTER the 0x004BF300 call, that call may change them)
//
// EAX AT THE RET (callee-EAX rule): the slot-216 method's result stays in EAX. In ZScrollArea's vtable (0x00651640) slot 216 is 0x004C2310 (ZScrollArea_vf216, RET 4), which ends in a virtual
// call (slot 211 of the same object, 0x004C23E0 ...), and ZScrollArea is the only class holding this function. A virtual method that returns without writing EAX hands back the EAX it
// was CALLED with, and in the original that is `mov eax,[esi]` = the vtable pointer (loaded after `mov ecx,[esi+0xA4]`). A plain C++ vcall returns whatever the compiler had in EAX, so the
// call goes through a naked thunk (ZScrollArea_vf083_CallThisEax1) that loads ECX, EAX (= the vtable pointer) and the stack argument exactly like the original.
//
// Verified in the function lab (tests/lab/ZScrollArea_vf083.cpp), full EAX compared; the slot-216 mock is a naked EAX pass-through that sometimes returns without writing EAX,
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
__declspec(naked) uint32_t __stdcall ZScrollArea_vf083_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZScrollArea_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004BF300, self);
    const uint32_t arg = rd<uint32_t>(self, 0xA4);                                           // mov ecx,[esi+0xA4]
    const uint32_t vt = rd<uint32_t>(self, 0);                                               // mov eax,[esi]: also the EAX at the call
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x360);
    return ZScrollArea_vf083_CallThisEax1(fn, u32(self), vt, arg);
}

} // namespace h2::impl
