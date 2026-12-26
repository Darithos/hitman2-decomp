// ZEngineDataBase::IsDerivedFrom -- 0x0041FDB0 -- is class `classId` derived from (or equal to) class `baseId`? Walks the class-info parent chain.
//
//   bool __thiscall ZEngineDataBase_IsDerivedFrom(ZEngineDataBase* this, uint32_t classId, uint32_t baseId);   // RET 8; modelled as uint32_t (see below)
//
// ci = GetClassInfo(classId) [0x00422BD0, __stdcall, 1 arg: it reads a global list, not ECX];
// while (ci) { if (*(uint32_t*)(ci + 0x23) == baseId) return true;  ci = *(uint32_t*)(ci + 0xC); }  return false;
// EAX at the ret (callers read AL, but the original defines more than AL):
//   not found : EAX == 0 exactly (ci is zero when the loop ends, then `xor al,al`);
//   found     : `mov al,1` only replaces AL, so EAX = (ci & 0xFFFFFF00) | 1, where ci is the matching class-info POINTER (upper 24 bits are junk to the
//               caller, but reproduced here so the full EAX matches). Therefore this is a uint32_t, NOT a bool.
// `this` is not used (it only stays in ECX across the call). Verified in the function lab (tests/lab/ZEngineDataBase_IsDerivedFrom.cpp), full EAX compared.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_IsDerivedFrom(void* /*self*/, void* /*edx*/, uint32_t classId, uint32_t baseId) {
    uint32_t ci = h2::callStd<uint32_t>(0x00422BD0, classId);
    while (ci != 0) {
        const void* const p = reinterpret_cast<const void*>(static_cast<uintptr_t>(ci));
        if (rd<uint32_t>(p, 0x23) == baseId) return (ci & 0xFFFFFF00u) | 1u;
        ci = rd<uint32_t>(p, 0xC);
    }
    return 0u;
}

} // namespace h2::impl
