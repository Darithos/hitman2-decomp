// CInventory_Load -- 0x0049EDC0 -- load the CInventory from the save stream: clear flag bit 6 of this->0x08, register the messages (0x0049DCC0), read the dword block at this+0x72 and the
// field block at this+0x122 from the stream and then call slot 3 (+0x0C) of the sub-object at this+0x1CE.
// Referenced only from a vtable slot (no direct caller).
//
//   uint32_t __thiscall CInventory_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the virtual call (see below)
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0049DCC0();                          // plain call, no ECX, no stack argument (RET), result dead (overwritten by `lea eax,[esi+0x72]`)
//   r1 = 0x0042BDE0(stream, this+0x72);    // operator>>: __thiscall, one stack argument (an ADDRESS), RET 4, writes all of EAX (`mov eax,esi`)
//   r2 = 0x0042C010(stream, this+0x122);   // operator>>: __thiscall, one stack argument (an ADDRESS), RET 4, writes all of EAX
//   r  = [[this+0x1CE]+0x0C](this+0x1CE);  // `mov edx,[esi+0x1ce] ; lea ecx,[esi+0x1ce] ; call [edx+0xc]`, no stack argument; the vtable at this+0x1CE is the object's own, slot 3
//   return (r & 0xFFFFFF00) | 1;           // `mov al,1`
//
// Callee-EAX: the virtual call's target is unknown (a member object of any class) and may return without writing EAX, so the call goes through a naked preload thunk that enters the callee
// with the original's EAX (= r2, the result of 0x0042C010, still in EAX at that point). Slot 3 is read from the vtable pointer stored at this+0x1CE by the object itself (not from a constructor
// in this function).
// Verified in the function lab (tests/lab/CInventory_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0xC]   (obj = this+0x1CE, EAX = result of 0x0042C010)
__declspec(naked) uint32_t __stdcall CInventoryLoad_CallSlot3(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0xC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CInventory_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callCdecl<uint32_t>(0x0049DCC0);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x72);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042C010, stream, p + 0x122);
    const uint32_t r = CInventoryLoad_CallSlot3(p + 0x1CE, r2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
