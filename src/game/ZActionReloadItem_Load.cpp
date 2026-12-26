// ZActionReloadItem_Load -- 0x00485840 -- load-game reader of ZActionReloadItem: reads the saved dword into this+0x28, a flag byte and, when the flag is set, a second dword that is turned
// into this+0x24 through a virtual method.
//
//   uint32_t __thiscall Load(void* this, void* loadStream);   // RET 4
//   stream >> (int*)(this+0x28);                       // 0x0042BDE0, thiscall on the stream, 1 stack arg (the address), RET 4; returns the stream (ESI) in EAX on every path (read)
//   r = stream >> (bool*)&flag;                        // 0x0042BE20, same shape; the flag byte lives in the original's ARGUMENT slot [esp+0x10] (a 4-byte slot, written by the callee)
//   if (flag byte == 0) return r & 0xFFFFFF00;         // `mov al,[slot]` : only AL is written, EAX bits 8..31 stay = the result of 0x0042BE20
//   stream >> (int*)&tmp;                              // 0x0042BDE0 into the local slot
//   this->field24 = this->vtable[9](tmp);              // call [vt+0x24] (vtable stored by the ctor 0x00485760 = 0x0064B430), EAX = vtable pointer at the call (preload thunk)
//   return that result;                                // EAX = the virtual call's result (it is also stored to this+0x24)
// The virtual call goes through a naked preload thunk (callee-EAX rule). Verified in tests/lab/ZActionReloadItem_Load.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push [esp+8](arg) ; call [eax+0x24]    (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZActionReloadItem_Load_Call9(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x24]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZActionReloadItem_Load(void* self, void* /*edx*/, void* stream) {
    uint32_t flagSlot = (uint32_t)(uintptr_t)stream;      // the original's argument slot, reused for the flag (the callee writes its low byte)
    uint32_t tmp = 0;
    h2::callThis<uint32_t>(0x0042BDE0, stream, (uint32_t)(uintptr_t)((uint8_t*)self + 0x28));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, stream, (uint32_t)(uintptr_t)&flagSlot);
    if ((uint8_t)flagSlot == 0) return r & 0xFFFFFF00u;
    h2::callThis<uint32_t>(0x0042BDE0, stream, (uint32_t)(uintptr_t)&tmp);
    const uint32_t v = ZActionReloadItem_Load_Call9(self, tmp);
    h2::wr<uint32_t>(self, 0x24, v);
    return v;
}

} // namespace h2::impl
