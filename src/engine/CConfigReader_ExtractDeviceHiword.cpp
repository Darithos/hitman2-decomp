// CConfigReader_ExtractDeviceHiword -- 0x00406E00 -- configreader.cpp: classify a string against three constants through the string compare 0x00619070.
//
//   uint32_t __stdcall CConfigReader_ExtractDeviceHiword(const char* s);   // RET 4, no ECX read (stdcall form); EAX = 0, 1, 2 or 0xFFFFFFFF (in full)
//
//   if (cmp(s, 0x00680EDC) == 0) return 0;                 // `xor ax,ax` after `test eax,eax ; jnz`: EAX was 0 already, so EAX = 0
//   if (cmp(s, 0x00680ED4) == 0) return 1;                 // `mov ax,1`: EAX was 0 (same test), so EAX = 1
//   r = cmp(s, 0x0068121C);  return ((r != 0 ? -1 : 0) & -3) + 2;   // neg ; sbb eax,eax ; and eax,-3 ; add eax,2  ->  r != 0 ? 0xFFFFFFFF : 2
//
// 0x00619070 is a __cdecl two-argument compare (plain RET, the caller does `add esp,8`) returning an int in EAX; arguments pushed (0x680EDC, s) so the C order is (s, const).
// Verified in the function lab (tests/lab/CConfigReader_ExtractDeviceHiword.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CConfigReader_ExtractDeviceHiword(void* /*ecx*/, void* /*edx*/, const char* s) {
    if (h2::callCdecl<uint32_t>(0x00619070, s, (const char*)0x00680EDC) == 0u) return 0u;
    if (h2::callCdecl<uint32_t>(0x00619070, s, (const char*)0x00680ED4) == 0u) return 1u;
    const uint32_t r = h2::callCdecl<uint32_t>(0x00619070, s, (const char*)0x0068121C);
    return ((r != 0u ? 0xFFFFFFFFu : 0u) & 0xFFFFFFFDu) + 2u;
}

} // namespace h2::impl
