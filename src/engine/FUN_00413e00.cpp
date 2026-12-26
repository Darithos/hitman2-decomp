// FUN_00413e00 -- 0x00413E00 -- vtable slot 65 (0x0063BE7C) of the class at vtable 0x0063BD78: `vsprintf(buf, fmt, va_list)` with an ignored first argument.
//
//   uint32_t __cdecl FUN_00413e00(uint32_t a1, uint32_t buf, uint32_t fmt, uint32_t ap);     // plain RET: the CALLER pops the four stack arguments; EAX = the result of 0x005A16FB
//
// return 0x005A16FB(buf, fmt, ap);      // __cdecl (3 pushes, ADD ESP,0xC); a1 = [esp+4] is never read; ECX (this) is never read either
//
// Convention: a method reached through a vtable slot, but the original ends in a plain RET with four stack arguments, so the caller must pop them (cdecl-style variadic family:
// 0x00414C70, the next slot, is the `...` form and calls the same 0x005A16FB). ECX is never read, hence the __cdecl free-function shape (no self/edx). No direct caller exists
// (xrefs are the two vtable entries 0x0063BE7C / 0x0063BFC4): the convention comes from the asm (plain RET + [esp+0x10] read), not from a caller.
// 0x005A16FB (81 bytes) is the CRT vsprintf: it ends in `mov eax,esi` (full EAX written on every path), so its result is returned as is.
// Verified in the function lab (tests/lab/FUN_00413e00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00413e00(uint32_t /*a1*/, uint32_t buf, uint32_t fmt, uint32_t ap) {
    return h2::callCdecl<uint32_t>(0x005A16FB, buf, fmt, ap);
}

} // namespace h2::impl
