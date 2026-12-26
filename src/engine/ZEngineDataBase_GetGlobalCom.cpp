// ZEngineDataBase::GetGlobalCom -- 0x00422260 -- returns the global CGlobalCom pointer.
//
//   CGlobalCom* __thiscall ZEngineDataBase::GetGlobalCom(ZEngineDataBase* this);     // RET; `this` is not used; EAX = the dword at 0x006A8C84
//
// return g_pGlobalCom;      // mov eax,[0x006A8C84]; ret   -- the full dword is the result (a pointer, may be null)
// First function of the lab v2 "globals" pipeline (tier 5, tools/lab_globals_task.md): the global is read through h2::g, the test declares it with Scene::global.
// Verified in the function lab (tests/lab/ZEngineDataBase_GetGlobalCom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_GetGlobalCom(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006A8C84);
}

} // namespace h2::impl
