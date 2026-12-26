// FUN_005b0940 -- 0x005B0940 -- SetVal overload with an extra argument, type 1: the low BYTE of the value argument is zero-extended back into its stack slot and the slot's address is passed.
//
//   uint32_t __thiscall FUN_005b0940(void* this, const char* name, uint32_t value, uint32_t extra);     // RET 12; only vtable data references (0x0063B2C0 / 0x0063B380.. / 0x0065F270 slots) and, for some, direct callers: thiscall, ECX = this
//
//   return 0x005B0F80(this, (name, 1, extra, &value_slot, 0));            // __thiscall, 5 stack arguments (RET 20); ECX is passed on unchanged
//
// EAX AT THE RET: the callee's result, all of EAX. The callee (0x005B0F80) writes EAX on EVERY path before it returns (its last instructions are `mov eax,[esp+0x24] ... call [vt+0xAC] ; ... ret`:
// the loaded value is what a virtual target that leaves EAX alone returns, independent of the caller's EAX), so a plain call is enough: no entryEax, no preload.
// The pointer argument points into this function's own frame in the original (its argument slot); here it points at a local dword of the same size (the callee reads a 4-byte value, see the format table at 0x006997D0).
// Verified in the function lab (tests/lab/FUN_005b0940.cpp: the callee is mocked, the mock logs the value BEHIND the pointer). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0940(void* self, void* /*edx*/, const char* name, uint32_t value, uint32_t extra) {
    uint32_t slot = value & 0xFFu;                                       // `movzx eax,byte [arg2] ; mov [arg2],eax`: the slot now holds the zero-extended byte
    return h2::callThis<uint32_t>(0x005B0F80, self, name, 1u, extra, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&slot)), 0u);
}

} // namespace h2::impl
