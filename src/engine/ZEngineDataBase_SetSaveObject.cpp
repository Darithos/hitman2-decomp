// ZEngineDataBase::SetSaveObject -- 0x004724A0 -- this->dword0 = param_1 (overwrites the vtable pointer slot of the object, as the original does); returns param_1 (mov eax,[esp+4] ... ret 4).
//
//   void* __thiscall SetSaveObject(ZEngineDataBase* this, ZSaveClass* param_1);   // RET 4; returns param_1
//
// EAX = param_1 (all 32 bits).
// Verified in the function lab (tests/lab/ZEngineDataBase_SetSaveObject.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEngineDataBase_SetSaveObject(void* self, void* /*edx*/, void* saveObject) {
    wr<uint32_t>(self, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(saveObject)));
    return saveObject;
}

} // namespace h2::impl
