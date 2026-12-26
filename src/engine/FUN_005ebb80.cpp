// FUN_005ebb80 -- 0x005EBB80 -- (runtime_signature) pump loop of a worker object: while its running flag [obj+0x801C] is set, poll it (virtual slot 13); when the poll says so, run two more
// steps (slots 26 and 14); then, if still running, run slot 27 and sleep 15 ms through the kernel32 import.
//
//   uint32_t __stdcall FUN_005ebb80(void* obj);        // RET 4, ECX never read (a free function with one stack argument); EAX = 0 (`xor eax,eax`, all of EAX)
//   (written as __fastcall(void* /*ecx*/, void* /*edx*/, void* obj): the stdcall form of this project)
//
//   if (byte [obj+0x801C]) {
//       sleep = [0x0063B064];                           // the IAT slot (a __stdcall API, one argument); read ONCE before the loop (`mov edi,[0x0063B064]`)
//       do {
//           if (AL of vcall slot 0x34/4 = 13 (obj))  { vcall slot 0x68/4 = 26 (obj);  vcall slot 0x38/4 = 14 (obj); }     // only AL of the poll is tested
//           if (!byte [obj+0x801C]) break;              // re-read after the poll
//           vcall slot 0x6C/4 = 27 (obj);
//           sleep(15);                                  // `push 0xF ; call edi`
//       } while (byte [obj+0x801C]);                    // re-read after the sleep
//   }
//   return 0;
//
// Virtual calls: ECX = obj, no stack arguments (nothing is pushed before them and the caller does no `add esp` afterwards, so each slot is RET 0). Receiver class unknown: the vtable the
// object stores is not visible here (the function is referenced as data from FUN_005eb830 at 0x005EBAEF), so slot numbers are plain `offset/4` of the call operands, not relative to a named vtable.
// The results of slots 26, 14, 27 are dead; slot 13's result is read as AL only. The IAT slot is a kernel32 import: the lab patches it with a mock (limit: the real API never runs).
// Size 85 as in the assignment (no alignment filler, no INT3). Verified in the function lab (tests/lab/FUN_005ebb80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ebb80(void* /*ecx*/, void* /*edx*/, void* obj) {
    if (h2::rd<uint8_t>(obj, 0x801C) != 0) {
        typedef void(__stdcall * SleepFn)(uint32_t);
        const SleepFn sleepApi = reinterpret_cast<SleepFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B064)));
        do {
            if ((h2::vcall<uint32_t>(obj, 0x34 / 4) & 0xFFu) != 0) {
                h2::vcall<uint32_t>(obj, 0x68 / 4);
                h2::vcall<uint32_t>(obj, 0x38 / 4);
            }
            if (h2::rd<uint8_t>(obj, 0x801C) == 0) break;
            h2::vcall<uint32_t>(obj, 0x6C / 4);
            sleepApi(15u);
        } while (h2::rd<uint8_t>(obj, 0x801C) != 0);
    }
    return 0u;
}

} // namespace h2::impl
