// ZEngineDataBase::GetZMsgName(unsigned short) -- 0x004206C0 -- look a message id up in the table of name pointers at +0xC37.
// 
//   const char* __thiscall ZEngineDataBase_GetZMsgName(ZEngineDataBase* this, uint16_t id);   // RET 4
// 
// id == 0 -> null;  otherwise the dword at this + 0xC37 + id * 4.  Only the low 16 bits of the stack argument are used.
//
// Verified in the function lab (tests/lab/ZEngineDataBase_GetZMsgName.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEngineDataBase_GetZMsgName(void* self, void* /*edx*/, uint16_t id) {
    if (id == 0) return nullptr;
    return rdp(self, 0x0C37 + 4u * id);
}

} // namespace h2::impl
