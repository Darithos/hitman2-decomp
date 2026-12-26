// ZEngineDataBase::FrameUpdate -- 0x004240F0 -- per-frame update: forward to the sub-object at +0xC4 (0x004251B0) when it exists.
//
//   uint32_t __thiscall ZEngineDataBase_FrameUpdate(ZEngineDataBase* this);        // RET; EAX = see below (entryEax on the null path)
//
// ecx = this->0xC4;  if (ecx == 0) return;       -- EAX untouched: the caller's EAX (entryEax, 2nd parameter; the hook stub passes it in EDX)
// return 0x004251B0(ecx);                        -- tail jump: __thiscall, no stack args, RET
//
// The callee 0x004251B0 loads EAX from a global on its 2nd instruction and every exit returns a freshly written EAX, so its result never depends on the entry EAX.
// Verified in the function lab (tests/lab/ZEngineDataBase_FrameUpdate.cpp), full EAX compared with a random entry EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_FrameUpdate(void* self, uint32_t entryEax) {
    void* const sub = rdp(self, 0xC4);
    if (sub == nullptr) return entryEax;
    return h2::callThis<uint32_t>(0x004251B0, sub);
}

} // namespace h2::impl
