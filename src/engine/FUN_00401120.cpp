// FUN_00401120 -- 0x00401120 -- show a modal message box (USER32!MessageBoxA) and report whether the answer was not 2 (IDCANCEL).
//
//   uint32_t __cdecl FUN_00401120(void);                            // plain RET, no argument, ECX/EDX not read (only caller: FUN_00401000 at 0x00401014: `call` then `test al,al`)
//
//   r = MessageBoxA(0, (char*)0x0068064C /*text*/, (char*)0x00680674 /*caption*/, 5 /*MB_RETRYCANCEL*/);     // call [0x0063B278], __stdcall, 4 arguments (pushed 5, 0x680674, 0x68064C, 0)
//   return (r & 0xFFFFFF00) | (r != 2 ? 1 : 0);                      // `cmp eax,2 ; setnz al ; ret`: ONLY AL is written, EAX bits 8..31 stay the API's result
//
// The two string addresses live in .data and are only passed on (gaddr), never read here. The IAT slot is read at the call, like the original (`call [mem]`).
// The lab maps the exe with unresolved imports: the test points the IAT dword 0x0063B278 at a logging __stdcall mock (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_00401120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_00401120() {
    typedef uint32_t(__stdcall * MessageBoxA_t)(uint32_t hWnd, const void* text, const void* caption, uint32_t type);
    const uint32_t r = reinterpret_cast<MessageBoxA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B278)))(0u, h2::gaddr(0x0068064C), h2::gaddr(0x00680674), 5u);
    return (r & 0xFFFFFF00u) | (r != 2u ? 1u : 0u);
}

} // namespace h2::impl
