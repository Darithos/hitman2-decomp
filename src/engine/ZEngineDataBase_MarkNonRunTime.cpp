// ZEngineDataBase::MarkNonRunTime -- 0x0041FD00 -- clear the "run time" flag byte (+0xBAC) once; when it was set, tail-jump to 0x00427EE0 on the sub-object at +0x4 if it exists.
//
//   uint32_t __thiscall ZEngineDataBase_MarkNonRunTime(ZEngineDataBase* this);     // RET; EAX = see below (entryEax: only AL is written)
//
// al = this->0xBAC;  if (al == 0) return;                         -- EAX = (caller's EAX & 0xFFFFFF00) | 0
// this->0xBAC = 0;  ecx = this->0x4;  if (ecx == 0) return;       -- EAX = (caller's EAX & 0xFFFFFF00) | al   (al = the old non-zero flag byte)
// return 0x00427EE0(ecx);                                         -- tail jump: __thiscall, no stack args, RET
//
// The callee 0x00427EE0 is `mov [ecx+0x24],0 ; ret` and never writes EAX, so the function returns EAX = (entryEax & 0xFFFFFF00) | al on every path; the callee is called through
// a naked thunk that loads ECX and EAX first (CallEax0). `entryEax` is the caller's EAX (2nd parameter; the hook stub passes it in EDX).
// Verified in the function lab (tests/lab/ZEngineDataBase_MarkNonRunTime.cpp), full EAX compared with a random entry EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZEngineDataBase_MarkNonRunTime_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_MarkNonRunTime(void* self, uint32_t entryEax) {
    const uint32_t al = rd<uint8_t>(self, 0xBAC);
    const uint32_t eax = (entryEax & 0xFFFFFF00u) | al;
    if (al == 0) return eax;
    wr<uint8_t>(self, 0xBAC, 0);
    const uint32_t sub = rd<uint32_t>(self, 0x4);
    if (sub == 0) return eax;
    return ZEngineDataBase_MarkNonRunTime_CallEax0(h2::resolveCall(0x00427EE0), sub, eax);
}

} // namespace h2::impl
