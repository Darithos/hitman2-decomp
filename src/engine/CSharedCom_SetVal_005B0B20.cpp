// CSharedCom_SetVal_005B0B20 -- 0x005B0B20 -- CSharedCom::SetVal(const char* name, const char* val) (PS2 twin: AddVal(this, name, CCOM_FORMAT_CHAR, val, 0)); the string pointer is passed by value.
//
//   uint32_t __thiscall CSharedCom_SetVal_005B0B20(void* this, const char* name, const char* value);     // RET 8; only vtable data references (0x0063B2C0 / 0x0063B380.. / 0x0065F270 slots) and, for some, direct callers: thiscall, ECX = this
//
//   return 0x005B10B0(this, (name, 2, value, 0));            // __thiscall, 4 stack arguments (RET 16); ECX is passed on unchanged
//
// EAX AT THE RET: the callee's result, all of EAX. The callee (0x005B10B0) writes EAX on EVERY path before it returns (its last instructions are `mov eax,[esp+0x24] ... call [vt+0xAC] ; ... ret`:
// the loaded value is what a virtual target that leaves EAX alone returns, independent of the caller's EAX), so a plain call is enough: no entryEax, no preload.
// The string pointer is passed through by value (no frame address is involved).
// Verified in the function lab (tests/lab/CSharedCom_SetVal_005B0B20.cpp: the callee is mocked, the mock logs ECX and every argument). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CSharedCom_SetVal_005B0B20(void* self, void* /*edx*/, const char* name, const char* value) {
    return h2::callThis<uint32_t>(0x005B10B0, self, name, 2u, value, 0u);
}

} // namespace h2::impl
