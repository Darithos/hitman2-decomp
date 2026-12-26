// CSharedCom_SetVal -- 0x005B0A10 -- CSharedCom::SetVal(const char* name, int val) (PS2 twin: AddVal(this, name, CCOM_FORMAT_int32, &val, 0)).
//
//   uint32_t __thiscall CSharedCom_SetVal(void* this, const char* name, int32_t value);     // RET 8; only vtable data references (0x0063B2C0 / 0x0063B380.. / 0x0065F270 slots) and, for some, direct callers: thiscall, ECX = this
//
//   return 0x005B10B0(this, (name, 4, &value, 0));            // __thiscall, 4 stack arguments (RET 16); ECX is passed on unchanged
//
// EAX AT THE RET: the callee's result, all of EAX. The callee (0x005B10B0) writes EAX on EVERY path before it returns (its last instructions are `mov eax,[esp+0x24] ... call [vt+0xAC] ; ... ret`:
// the loaded value is what a virtual target that leaves EAX alone returns, independent of the caller's EAX), so a plain call is enough: no entryEax, no preload.
// The pointer argument points into this function's own frame in the original (its argument slot); here it points at a local dword of the same size (the callee reads a 4-byte value, see the format table at 0x006997D0).
// Verified in the function lab (tests/lab/CSharedCom_SetVal.cpp: the callee is mocked, the mock logs the value BEHIND the pointer). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CSharedCom_SetVal(void* self, void* /*edx*/, const char* name, int32_t value) {
    int32_t slot = value;                                                // the argument's stack slot, passed by address
    return h2::callThis<uint32_t>(0x005B10B0, self, name, 4u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&slot)), 0u);
}

} // namespace h2::impl
