// ZActor vtable slot 350 -- 0x00469EE0 -- look a name up (case-insensitively) in the static table at 0x00647568 and return its value.
//
//   uint32_t __thiscall ZActor_vf350(ZActor* this, const char* name);        // RET 4; `this` (ECX) is not used. EAX = the table value of the first matching entry, else 0
//
// The table has 17 entries (0x11) of 8 bytes: {const char* name; uint32_t value;} at 0x00647568 (values 1..9, 11..18).
// for (i = 0; i < 17; ++i)  if (_strcmpi(name, table[i].name) == 0) return table[i].value;      // 0x00619070 is __cdecl (2 args, the caller pops them); only "== 0" is tested
// return 0;
// Verified in the function lab (tests/lab/ZActor_vf350.cpp), the strcmpi callee 0x00619070 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf350(void* /*self*/, void* /*edx*/, const char* name) {
    for (uint32_t i = 0; i < 0x11; ++i) {
        const void* const entry = reinterpret_cast<const void*>(static_cast<uintptr_t>(0x00647568 + 8 * i));
        const char* const key = static_cast<const char*>(rdp(entry, 0));
        if (h2::callCdecl<int>(0x00619070, name, key) == 0) return rd<uint32_t>(entry, 4);
    }
    return 0u;
}

} // namespace h2::impl
