// ZEngineDataBase::DeleteSceneChunk -- 0x00423DE0 -- hand the CHUNKFILE pointer to the engine function 0x004029D0 and return what it returns.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteSceneChunk(ZEngineDataBase* this, CHUNKFILE* chunk);   // RET 4; `this` is not used; EAX = the 0x004029D0 result (NOT void)
//
// 0x004029D0 is __cdecl with one stack argument (the original pops it itself: `pop ecx` after the call). Nothing runs after that call except `pop ecx` and
// `ret 4`, so the callee's EAX reaches the caller: it is returned here.
// Verified in the function lab (tests/lab/ZEngineDataBase_DeleteSceneChunk.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_DeleteSceneChunk(void* /*self*/, void* /*edx*/, void* chunk) {
    return h2::callCdecl<uint32_t>(0x004029D0, chunk);
}

} // namespace h2::impl
