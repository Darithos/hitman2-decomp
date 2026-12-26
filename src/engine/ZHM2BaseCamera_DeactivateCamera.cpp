// ZHM2BaseCamera_DeactivateCamera -- 0x004EA0B0 -- (hm2basecamera.cpp; called directly by ZHM2Camera1stp_DeactivateCamera 0x004EC3B1 and a vtable slot) clear the camera's active byte and register
// two camera-state entries with the engine object.
//
//   uint32_t __thiscall ZHM2BaseCamera_DeactivateCamera(void* this);       // plain RET, no stack argument; EAX = the result of the last slot-22 call
//
//   this[0x84] = 0 (byte);                                    // stored AFTER the vtable pointer was read and the two arguments pushed, BEFORE the call
//   this.vf23(0x10, 0);                                       // `push 0 ; push 0x10 ; call [eax+0x5C]`: slot 0x5C/4 = 23 of this's own vtable, TWO stack arguments (nothing cleans up after it); result dead
//   o1 = 0x00422270([g_pSysInterface + 0x98]);                // __thiscall, no stack argument, RET; g_pSysInterface 0x006A8C64 read (unchecked) twice, once per call
//   o1.vf22(0x0068BF00, this[0x128], 3);                      // `call [edx+0x58]`: slot 22, THREE stack arguments (address of a global, a field, 3); result dead (EAX at the call = o1)
//   o2 = 0x00422270([g_pSysInterface + 0x98]);                // the global is RE-READ
//   return o2.vf22(0x0068BEEC, this[0x12C], 3);               // EAX = this result; at the call EAX = o2 (`mov ecx,eax`)
//
// Pop counts are read from the pushes (each call pushes all of its arguments and nothing relies on a leftover: the function ends in `pop esi ; ret` with no cleanup, so the slot must pop what is pushed;
// slot 23 of this's class and slot 22 of the engine-object class `receiver unknown`, the wide-set list shows other classes with other pops for those numbers). The last call goes through a naked
// preload thunk (EAX = ECX = o2) and the lab mock is a naked pass-through. 0x0068BF00 / 0x0068BEEC are addresses of globals (h2::gaddr), passed unchanged.
// Verified in the function lab (tests/lab/ZHM2BaseCamera_DeactivateCamera.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,ecx ; push a3 ; push a2 ; push a1 ; mov edx,[ecx] ; call [edx+0x58] ; ret 16
__declspec(naked) uint32_t __stdcall D0B0_Vf22(void* /*obj*/, void* /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  edx, [ecx]
        call dword ptr [edx + 58h]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZHM2BaseCamera_DeactivateCamera(void* self, void* /*edx*/) {
    h2::wr<uint8_t>(self, 0x84, 0u);
    h2::vcall<uint32_t>(self, 23, 0x10u, 0u);
    void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o1 = h2::callThis<void*>(0x00422270, e1);
    const uint32_t f1 = h2::rd<uint32_t>(self, 0x128);
    D0B0_Vf22(o1, h2::gaddr(0x0068BF00), f1, 3u);                 // result dead; same thunk so EAX at the call is o1 like the original
    void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o2 = h2::callThis<void*>(0x00422270, e2);
    const uint32_t f2 = h2::rd<uint32_t>(self, 0x12C);
    return D0B0_Vf22(o2, h2::gaddr(0x0068BEEC), f2, 3u);
}

} // namespace h2::impl
