// ZWindElement_Load2 -- 0x004B1420 -- vtable method (data ref 0x0064E87C): ask the object at this+0x72 (slot 58) for the item named by the string at 0x00689E98 and store the answer at this+0x76.
//
//   uint32_t __thiscall ZWindElement_Load2(void* this);   // plain RET, no stack argument; EAX = the slot-58 call's result (the value stored at this+0x76)
//
//   obj = [this+0x72];  r = obj.vf58(0x00689E98);  [this+0x76] = r;  return r;
//
// The string address 0x00689E98 (.data, "WindControl" in the PS2 twin) is passed as an ADDRESS (h2::gaddr), never read. Callee-EAX (R1): the receiver is a pointer loaded from memory (any
// class), EAX at the call is the vtable pointer (`mov eax,[ecx]`) and the result stays in EAX to the `ret`: the call goes through a naked preload thunk and the result is stored and returned as
// it is. One `push` and no nested call: one stack argument (the slot's RET 4 follows from the original being balanced). Vtable reference only.
// Verified in the function lab (tests/lab/ZWindElement_Load2.cpp; slot 58 is a naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax+0xE8]   -- the virtual call with EAX = the vtable pointer, one stack argument
__declspec(naked) uint32_t __stdcall ZWindElement_Load2_VCall58(void* /*obj*/, void* /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0E8h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZWindElement_Load2(void* self, uint32_t /*edx*/) {
    void* const obj = h2::rdp(self, 0x72);
    const uint32_t r = ZWindElement_Load2_VCall58(obj, h2::gaddr(0x00689E98));
    h2::wr<uint32_t>(self, 0x76, r);
    return r;
}

} // namespace h2::impl
