// ZEngineDataBase::CorrectEditorDestGroup -- 0x0041E580 -- Returns its SECOND stack argument unchanged (mov eax,[esp+8]; ret 8). Nothing is read or written through this/param_1.
//
//   uint32_t __thiscall CorrectEditorDestGroup(ZEngineDataBase* this, SCompiledGeom* param_1, uint32_t param_2);   // RET 8
//
// ECX (this) and the first stack argument are not used but both stack dwords are popped (RET 8).
// EAX = the second stack dword (all 32 bits).
// Verified in the function lab (tests/lab/ZEngineDataBase_CorrectEditorDestGroup.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_CorrectEditorDestGroup(void* self, void* /*edx*/, void* /*geom*/, uint32_t param2) {
    return param2;
}

} // namespace h2::impl
