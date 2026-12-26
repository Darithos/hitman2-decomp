// FUN_005b6f80 -- 0x005B6F80 -- iozip.cpp (module guess): write n bytes to the CRT stream held in *pfile: return fwrite(buf, 1, n, *pfile) (0x00618EC0, MSVC CRT fwrite).
//
//   uint32_t __stdcall FUN_005b6f80(const void* buf, uint32_t n, void* pfile);    // RET 0xC, ECX never read (declared __fastcall with the unread ECX / EDX placeholders)
//
//   return 0x00618EC0(buf, 1, n, *(uint32_t*)pfile);         // __cdecl (`add esp,0x10` after the call), 4 arguments; result = all of EAX
// Callee-EAX: 0x00618EC0 writes EAX on every path before its `leave ; ret` (the fwrite count). It does not read ECX (its `push ecx` only reserves the local [ebp-4], written before any
// read) nor EDX on entry.
// Convention: no ECX read, RET 0xC; referenced only as a table slot (table 0x0065F4B8, dword 0x0065F528 = slot 28); no direct caller.
// Verified in the function lab (tests/lab/FUN_005b6f80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6f80(void* /*ecx*/, void* /*edx*/, void* buf, uint32_t n, void* pfile) {
    const uint32_t f = h2::rd<uint32_t>(pfile, 0);
    return h2::callCdecl<uint32_t>(0x00618EC0, buf, 1u, n, f);
}

} // namespace h2::impl
