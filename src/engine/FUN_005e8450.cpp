// FUN_005e8450 -- 0x005E8450 -- scriptvm.cpp: look a name up in a table of 16-bit string ids (case-insensitive) and return the matching dword from a parallel value table, or -1.
//
//   uint32_t __thiscall FUN_005e8450(void* this, const char* name);        // RET 4; EAX = [[this+0xA] + i*4] for the first match, else 0xFFFFFFFF
//
//   for (i = 0; i < (uint16_t)[this+4]; ++i) {            // the loop test compares the word with the SIGNED index (`jl`) after a first `cmp word,0 ; jbe` entry test
//       s = 0x005E9420(ECX = [this+0xE], (uint16_t)[[this+6] + i*2]) ;       // thiscall, one stack argument (RET 4: its code is `jmp 0x005E9390`), returns the string pointer
//       if (0x00619070(s, name) == 0) return [[this+0xA] + i*4] ;            // __cdecl strcmpi-style (RET 0, `add esp,8`)
//   }
//   return -1 ;
//
// The original pushes `name` (EBX) and the 16-bit id before the first call: 0x005E9420 pops the id (RET 4) and the name stays on the stack as the SECOND argument of 0x00619070 (the first is the
// pointer in EAX), hence the `add esp,8` after the second call. Verified in the function lab (tests/lab/FUN_005e8450.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall FUN_005e8450(void* self, void* /*edx*/, uint32_t name) {
    int32_t i = 0;
    if (rd<uint16_t>(self, 4) != 0u) {
        do {
            const uint32_t tab = rd<uint32_t>(self, 6);
            const uint32_t id = rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(tab)), static_cast<uintptr_t>(i) * 2u);
            const uint32_t s = h2::callThis<uint32_t>(0x005E9420, rdp(self, 0xE), id);
            if (h2::callCdecl<uint32_t>(0x00619070, s, name) == 0u) {
                const uint32_t vt = rd<uint32_t>(self, 0xA);
                return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), static_cast<uintptr_t>(i) * 4u);
            }
            ++i;
        } while (i < static_cast<int32_t>(rd<uint16_t>(self, 4)));
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
