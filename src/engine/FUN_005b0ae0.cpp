// FUN_005b0ae0 -- 0x005B0AE0 -- SetVal overload with an extra argument, type 2: the value argument (a string pointer) is passed by value.
//
//   uint32_t __thiscall FUN_005b0ae0(void* this, const char* name, const char* value, uint32_t extra);     // RET 12; only vtable data references (0x0063B2C0 / 0x0063B380.. / 0x0065F270 slots) and, for some, direct callers: thiscall, ECX = this
//
//   return 0x005B0F80(this, (name, 2, extra, value, 0));            // __thiscall, 5 stack arguments (RET 20); ECX is passed on unchanged
//
// EAX AT THE RET: the callee's result, all of EAX. The callee (0x005B0F80) writes EAX on EVERY path before it returns (its last instructions are `mov eax,[esp+0x24] ... call [vt+0xAC] ; ... ret`:
// the loaded value is what a virtual target that leaves EAX alone returns, independent of the caller's EAX), so a plain call is enough: no entryEax, no preload.
// The string pointer is passed through by value (no frame address is involved).
// Verified in the function lab (tests/lab/FUN_005b0ae0.cpp: the callee is mocked, the mock logs ECX and every argument). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0ae0(void* self, void* /*edx*/, const char* name, const char* value, uint32_t extra) {
    return h2::callThis<uint32_t>(0x005B0F80, self, name, 2u, extra, value, 0u);
}

} // namespace h2::impl
