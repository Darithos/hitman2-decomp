// FUN_004972C0 -- 0x004972C0 -- vtable method getter: returns the dword stored in the global 0x0068860C (initial value 0x006885D4, an address inside .data).
//
//   uint32_t __thiscall FUN_004972c0(void* this);   // plain RET, no stack argument; EAX = [0x0068860C] (all 32 bits)
//
//   mov eax,[0x0068860C] ; ret
//
// Referenced only from a vtable (data xref 0x0064C004), ECX is never read. Global 0x0068860C: read once, width 4, not flagged as a pointer by the scan (the value is returned, not dereferenced here).
// Verified in the function lab (tests/lab/FUN_004972c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004972c0(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068860C);
}

} // namespace h2::impl
