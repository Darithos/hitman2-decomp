// FUN_0049f490 -- 0x0049F490 -- vtable method (slot 10 of the second class in the vtable block at 0x0064CF10): call FUN_0049f300(this, 0.1f).
//
//   uint32_t __thiscall FUN_0049f490(void* this);   // no stack argument, plain RET; EAX = the result of 0x0049F300
//
//   push 0x3DCCCCCD (0.1f) ; call 0x0049F300 ; ret      ECX = this is passed through untouched; 0x0049F300 is __thiscall with ONE stack argument (RET 4)
//
// EAX AT THE RET: the result of 0x0049F300. Its single `ret` is reached after `call [edx+0x80]` / `test al,al` with EAX loaded by `lea eax,[esp+..]` first on every path, so it never
// returns the caller's EAX; a plain call is enough (no entryEax, no preload).
// Verified in the function lab (tests/lab/FUN_0049f490.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049f490(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0049F300, self, 0x3DCCCCCDu);
}

} // namespace h2::impl
