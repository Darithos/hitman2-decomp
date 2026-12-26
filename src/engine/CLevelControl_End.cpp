// CLevelControl::End -- 0x004FC5E0 -- vtable slot 26 of the CLevelControl vtables: run the base-class end handler 0x00506310, then tell the global-com object to set a value:
// `com = GetGlobalCom(); com->vf8(0x0068C708, 0x0068CEB4)`. Returns the EAX of that virtual call.
//
//   uint32_t __thiscall CLevelControl_End(void* this);     // plain RET (no stack argument); EAX = the virtual call's EAX (all of it comes from the callee: see below)
//
//   0x00506310(this);                                      // __thiscall, RET 0, reads ECX first; its result is dead (EAX is overwritten by the next load)
//   sys = [0x006A8C64];                                    // g_pSysInterface, global POINTER, read unchecked
//   eng = [sys+0x98];                                      // the engine object (ZEngineDataBase)
//   com = 0x00422260(eng);                                 // GetGlobalCom: `mov eax,[0x006A8C84] ; ret`, ECX unused; EAX = the com object (all of EAX)
//   vt  = [com];                                           // `mov edx,[eax]`
//   return com.vf8(0x0068C708, 0x0068CEB4);                // `push 0x68ceb4 ; push 0x68c708 ; mov ecx,eax ; call [edx+0x20]`, RET 8 (SetVal, 0x005B0B20: the class at 0x0065F270)
//
// Callee-EAX (R1): the vf8 call's result is returned and the slot's target can be any subclass, so the call goes through a naked thunk that enters it like the original: ECX = com,
// EAX = com (GetGlobalCom's result is still in EAX), EDX = the vtable. The two stack arguments are addresses of globals in .data (0x0068C708, 0x0068CEB4: immediates, not accessed).
// Arity: slot 8 of the com class (vtable 0x0065F270) is 0x005B0B20, `ret 8` (data/vtables_raw.json has no CGlobalCom; read from the exe).
// Verified in the function lab (tests/lab/CLevelControl_End.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,com ; mov eax,com ; mov edx,[eax] ; push 0x68ceb4 ; push 0x68c708 ; call [edx+0x20]     (EAX = com at the call)
__declspec(naked) uint32_t __stdcall CLevelControl_End_Call8(void* /*com*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        push 0x0068CEB4
        push 0x0068C708
        call dword ptr [edx + 0x20]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CLevelControl_End(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    return CLevelControl_End_Call8(com);
}

} // namespace h2::impl
