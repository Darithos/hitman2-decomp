// FUN_00401000 -- 0x00401000 -- a startup check: silence the system error dialogs (KERNEL32!SetErrorMode(1)), ask FUN_00401040 / FUN_00401120 whether to go on, restore SetErrorMode(0).
//
//   uint32_t __cdecl FUN_00401000(void);                            // plain RET, no argument, ECX/EDX not read (caller FUN_00402350 at 0x004023E2: `call 0x00401000 ; test al,al ; jz`)
//
//   SetErrorMode = [0x0063B140];                                     // the IAT dword is read ONCE (`mov esi,[0x0063B140]`), both API calls go through that register (__stdcall, 1 argument)
//   SetErrorMode(1);
//   if (!(FUN_00401040() & 0xFF)) {                                  // FUN_00401040 always returns 1, so the loop below is dead code in this exe, but it is part of the function
//       for (;;) {
//           if (!(FUN_00401120() & 0xFF)) { r = SetErrorMode(0); return (r & 0xFFFFFF00) | 0; }      // `xor al,al`
//           if (FUN_00401040() & 0xFF) break;
//       }
//   }
//   r = SetErrorMode(0);
//   return (r & 0xFFFFFF00) | 1;                                     // `mov al,1`
//
// EAX AT THE RET: both exits write only AL after `call esi` (SetErrorMode(0)), so EAX bits 8..31 are the API's result: the whole EAX is (r & 0xFFFFFF00) | al.
// The two direct callees are __cdecl-compatible plain functions without arguments that do not read ECX (0x00401040: xor/inc/ret; 0x00401120: pushes + IAT call); only their AL is tested.
// The lab mocks the IAT slot 0x0063B140 and both callee call sites (see the test header for the limit: the real API never runs).
// Verified in the function lab (tests/lab/FUN_00401000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00401000() {
    typedef uint32_t(__stdcall * SetErrorMode_t)(uint32_t mode);
    const SetErrorMode_t setErrorMode = reinterpret_cast<SetErrorMode_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B140)));
    setErrorMode(1u);
    if ((h2::callCdecl<uint32_t>(0x00401040) & 0xFFu) == 0u) {
        for (;;) {
            if ((h2::callCdecl<uint32_t>(0x00401120) & 0xFFu) == 0u) {
                const uint32_t r = setErrorMode(0u);
                return r & 0xFFFFFF00u;                              // xor al,al
            }
            if ((h2::callCdecl<uint32_t>(0x00401040) & 0xFFu) != 0u) break;
        }
    }
    const uint32_t r = setErrorMode(0u);
    return (r & 0xFFFFFF00u) | 1u;                                   // mov al,1
}

} // namespace h2::impl
