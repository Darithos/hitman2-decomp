// ZEngineDataBase::CheckBaseGeomPtr -- 0x00422280 -- forward to the sub-object at +0x4 (0x004284C0), or return 0 when there is none.
//
//   uint32_t __thiscall ZEngineDataBase_CheckBaseGeomPtr(ZEngineDataBase* this, void* geom);     // RET 4; EAX = see below
//
// ecx = this->0x4;
// if (ecx == 0) return 0;                       -- `xor al,al ; ret 4`: EAX = (caller's EAX & 0xFFFFFF00): only AL is written (entryEax, 2nd parameter)
// return 0x004284C0(ecx, geom);                 -- tail jump: __thiscall, 1 stack arg (the callee's `ret 4`); its EAX = (result of its 0x005AE000 call & 0xFFFFFF00) | carry (`setc al`)
//
// The callee starts with `mov eax,[esp+4]`, so its EAX never depends on the entry EAX: a plain call that returns the callee's EAX is exact.
// Verified in the function lab (tests/lab/ZEngineDataBase_CheckBaseGeomPtr.cpp), full EAX compared with a random entry EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_CheckBaseGeomPtr(void* self, uint32_t entryEax, void* geom) {
    void* const sub = rdp(self, 0x4);
    if (sub == nullptr) return entryEax & 0xFFFFFF00u;
    return h2::callThis<uint32_t>(0x004284C0, sub, geom);
}

} // namespace h2::impl
