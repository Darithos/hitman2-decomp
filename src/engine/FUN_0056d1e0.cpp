// FUN_0056d1e0 -- 0x0056D1E0 -- levelcontrol_if.cpp: script routine (its address is pushed at 0x0056CC66 and registered with 0x0056CBD0, like its siblings 0x0056D1C0..0x0056D240
// and the verified FUN_0056d260): look up the "LevelControlCode" object (0x0056D040) and, when it exists, call its slot 40 (+0xA0, no argument). The parameter record is
// not used.
//
//   uint32_t __stdcall FUN_0056d1e0(void* params /*unused*/);          // RET 4; ECX and EDX not read
//
//   o = 0x0056D040() ;  if (o == 0) return 0 ;  return o->vf40() ;
// Convention from the bytes: RET 4 with one (unread) stack argument; ECX is not read here and 0x0056D040 does not read it either (its `push ecx` only reserves a local that
// it overwrites at 0x0056D056 before reading it; its callees get ECX loaded afresh): __stdcall, declared in the __fastcall (ecx, edx, arg) form. 0x0056D040 takes no stack
// argument (plain RET) and is called as a plain no-argument function (mocked as __cdecl: nothing to pop, ECX provably ignored).
// Slot 40 of the found object: receiver class unknown (an object returned by the lookup). Its pop count from the original's frame: no push and `ret 4` right after the call,
// which reads the caller's return address only if the slot pops 0.
// EAX: 0 when the lookup returns 0 (`test eax,eax ; je` with EAX = 0); else the slot's EAX. Callee-EAX rule: the original enters the slot with EAX = the object pointer
// (EDX = its vtable); the call goes through the naked preload thunk FUN_0056d1e0_CallEax with the same ECX / EAX / EDX.
// Verified in the function lab (tests/lab/FUN_0056d1e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// EAX = ECX = obj, EDX = [obj] ; call [EDX+0xA0] (slot 40, no stack argument)
__declspec(naked) uint32_t __stdcall FUN_0056d1e0_CallEax(uint32_t /*obj*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  edx, dword ptr [eax]
        mov  ecx, eax
        call dword ptr [edx + 0A0h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0056d1e0(void* /*ecx*/, void* /*edx*/, void* /*params*/) {
    const uint32_t o = h2::callCdecl<uint32_t>(0x0056D040);
    if (o == 0u) return 0u;
    return FUN_0056d1e0_CallEax(o);
}

} // namespace h2::impl
