// ZEngineDataBase::GetSceneName -- 0x0041D090 -- tail-jump to 0x005B3060 with ECX = this + 0xBB7 (the scene-name string embedded in the object).
//
//   uint32_t __thiscall ZEngineDataBase_GetSceneName(ZEngineDataBase* this);       // RET; EAX = the 0x005B3060 result
//
// add ecx,0xBB7 ; jmp 0x005B3060.  0x005B3060 is `mov eax,[ecx] ; ret` (writes the whole EAX): the function returns the first dword of the string (callers treat it as a char*
// in the decompile, but EAX is what the callee leaves).
// Verified in the function lab (tests/lab/ZEngineDataBase_GetSceneName.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_GetSceneName(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005B3060, static_cast<uint8_t*>(self) + 0xBB7);
}

} // namespace h2::impl
