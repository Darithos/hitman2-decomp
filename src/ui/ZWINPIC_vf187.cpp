// ZWINPIC vtable slot 187 -- 0x004C4FE0 -- returns the dword global 0x0068B0AC.
//
//   uint32_t __thiscall ZWINPIC_vf187(ZWINPIC* this);   // RET; `this` is not used
//
// return *(uint32_t*)0x0068B0AC;          // mov eax,[0x0068B0AC]; ret -- the full dword is the result
// Global read: 0x0068B0AC (r, 4 bytes, value). Verified in the function lab (tests/lab/ZWINPIC_vf187.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWINPIC_vf187(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068B0AC);
}

} // namespace h2::impl
