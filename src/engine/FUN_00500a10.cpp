// FUN_00500a10 -- 0x00500A10 -- level-control vtable method (no direct caller; the string at 0x0068C900 is the second argument): run 0x00506310 on this, then register the current scene name in the global com object:
// com.SetVal("strCurrentScene", 0x0068C900). Returns the virtual call's EAX.
//
//   uint32_t __thiscall FUN_00500a10(void* this);                // plain RET, no stack argument (vtable slot only: convention from the asm, `call 0x506310` runs on the entry ECX)
//
//   0x00506310(this);                                            // __thiscall, no stack argument, plain RET; its result is dead (`mov eax,[g]` follows)
//   engine = *(void**)(*(void**)0x006A8C64 + 0x98);              // g_pSysInterface->engine (read unchecked)
//   com = 0x00422260(engine);                                    // ZEngineDataBase::GetGlobalCom: returns the dword at 0x006A8C84 in EAX, ignores ECX
//   return com->vf8(0x0068C708 /*"strCurrentScene"*/, 0x0068C900 );      // `mov edx,[eax] ; push 0x68C900 ; push 0x68C708 ; mov ecx,eax ; call [edx+0x20]` (CSharedCom::SetVal, RET 8)
//
// EAX (R1): the virtual call is entered with EAX = com (`mov ecx,eax` leaves EAX alone) through a naked preload thunk, and its result is returned unchanged.
// Verified in the function lab (tests/lab/FUN_00500a10.cpp): g_pSysInterface is a Scene global pointer; 0x00422260 returns a mock com object whose slot 8 is a naked EAX pass-through mock. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,ecx ; push b ; push a ; mov edx,[eax] ; call [edx+0x20]   -- virtual slot 8, two stack arguments (RET 8), entered with EAX = ECX = obj
__declspec(naked) uint32_t __stdcall F502C40_VCall8(void* /*obj*/, const void* /*a*/, const void* /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  edx, [eax]
        call dword ptr [edx + 20h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00500a10(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const com = reinterpret_cast<void*>(h2::callThis<uint32_t>(0x00422260, engine));
    return F502C40_VCall8(com, h2::gaddr(0x0068C708), h2::gaddr(0x0068C900));
}

} // namespace h2::impl
