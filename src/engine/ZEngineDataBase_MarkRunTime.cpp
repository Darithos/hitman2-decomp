// ZEngineDataBase::MarkRunTime -- 0x0041FCE0 -- set the "run time" flag byte (+0xBAC) to 1 once; the first time, tail-jump to 0x00427EF0 on the sub-object at +0x4 if it exists.
//
//   uint32_t __thiscall ZEngineDataBase_MarkRunTime(ZEngineDataBase* this);        // RET; EAX = see below (entryEax: only AL is written on the early paths)
//
// al = this->0xBAC;  if (al != 0) return;                         -- EAX = (caller's EAX & 0xFFFFFF00) | al
// this->0xBAC = 1;  ecx = this->0x4;  if (ecx == 0) return;       -- EAX = (caller's EAX & 0xFFFFFF00) | 0   (al was 0)
// return 0x00427EF0(ecx);                                         -- tail jump: __thiscall, no stack args, RET
//
// The callee 0x00427EF0 overwrites EAX at its 5th instruction (`mov eax,0x24924925`) and ends with the result of its allocator call, whatever EAX the caller had: its result is returned
// by a plain call. The early paths only write AL (`mov al,[ecx+0xBAC]`), so bits 8..31 are the caller's: entryEax (2nd parameter; the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/ZEngineDataBase_MarkRunTime.cpp), full EAX compared with a random entry EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_MarkRunTime(void* self, uint32_t entryEax) {
    const uint32_t al = rd<uint8_t>(self, 0xBAC);
    const uint32_t eax = (entryEax & 0xFFFFFF00u) | al;
    if (al != 0) return eax;
    wr<uint8_t>(self, 0xBAC, 1);
    void* const sub = rdp(self, 0x4);
    if (sub == nullptr) return eax;
    return h2::callThis<uint32_t>(0x00427EF0, sub);
}

} // namespace h2::impl
