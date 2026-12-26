// ZEngineDataBase::RemapCreatedDataBlock -- 0x0041E590 -- forwards to the DBLK remap routine 0x005BFAF0 with `block` as its `this`.
//
//   uint32_t __thiscall ZEngineDataBase_RemapCreatedDataBlock(ZEngineDataBase* this, DBLK* block, const uint32_t* p2, uint32_t p3, const uint32_t* p4);   // RET 0x10
//
// `this` (the ZEngineDataBase) is not used. return callee(ECX = block).(p2, p3, p4, 0, 0)  -- 0x005BFAF0 is __thiscall with 5 stack args (RET 0x14);
// the original pushes 0, 0, p4, p3, p2 (so p2 is the first C argument) and loads ECX from the first stack argument `block`.
// EAX at the ret is the callee's result, passed straight through (callers can read it).
// Verified in the function lab (tests/lab/ZEngineDataBase_RemapCreatedDataBlock.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_RemapCreatedDataBlock(void* /*self*/, void* /*edx*/, void* block, const uint32_t* p2, uint32_t p3, const uint32_t* p4) {
    return h2::callThis<uint32_t>(0x005BFAF0, block, p2, p3, p4, 0u, 0u);
}

} // namespace h2::impl
