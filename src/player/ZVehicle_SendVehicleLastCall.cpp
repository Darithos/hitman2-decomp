// ZVehicle_SendVehicleLastCall -- 0x00595DB0 -- vehicle.cpp: send a message record {0x00693A50, a2, 0, ref(this)} to virtual slot 72 of the vehicle.
//
//   uint32_t __thiscall ZVehicle_SendVehicleLastCall(ZVehicle* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = what the virtual call leaves
//
//   rec[0] = 0x00693A50 ; rec[1] = a2 ; rec[2] = 0 ;                                   // 16-byte stack record (the original's `sub esp,0x10`)
//   rec[3] = 0x00424310(g_pSysInterface->0x98, this) ;                                 // __thiscall, 1 stack arg (GeomPtrToRef: writes all of EAX on every path, read in 0x004283E0/0x00428370)
//   return this->vf72(a1, (uint16_t)this[0x24C], &rec) ;                              // call [vtable+0x120], 3 stack args, RET 12; vtable = [this]
//
// Receiver / slot: `this` is a ZVehicle (vtable 0x0065E338; ZCar 0x0065DCA8 and ZMoveOnSpline 0x0065E010 inherit the same slot): slot 72 = (0x120 / 4) = 0x0043E420, RET 12 in all three vtables, so the
// 3 pushed arguments are all popped by the call and nothing is left over (rule m: the family agrees, written normally).
// Callee-EAX: EAX at the virtual call is a1 (`mov eax,[esp+0x1c]`) and the result reaches EAX untouched, so the call goes through a naked preload thunk (ECX = this, EAX = a1, vtable read in the
// thunk) and the lab mock is a naked pass-through. Global: g_pSysInterface 0x006A8C64 (unchecked pointer, read once). Verified in tests/lab/ZVehicle_SendVehicleLastCall.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push p ; push w ; push a1 ; call [edx+0x120]   (ECX = this, EAX = a1 at the call)
__declspec(naked) uint32_t __stdcall sri00595db0_Call72(void* /*self*/, uint32_t /*a1*/, uint32_t /*w*/, void* /*rec*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 120h]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZVehicle_SendVehicleLastCall(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t rec[4];                                   // the original's 0x10-byte frame area
    rec[0] = 0x00693A50u;
    rec[1] = a2;
    rec[2] = 0u;
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    rec[3] = h2::callThis<uint32_t>(0x00424310, helper, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    const uint32_t w = h2::rd<uint16_t>(self, 0x24C);
    return sri00595db0_Call72(self, a1, w, rec);
}

} // namespace h2::impl
