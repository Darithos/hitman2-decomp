// FUN_004285e0 -- 0x004285E0 -- subtract the dword at this+4 from an argument (the inverse of FUN_004285d0: pool offset from a pointer; caller CheckBaseGeomPtr 0x004284CC).
//
//   uint32_t __thiscall FUN_004285e0(void* this, uint32_t a);      // RET 4; ECX = this (`mov ecx,[esi+0x14]` before the push); EAX = a - [this+4], all of EAX
//
// The caller keeps the result in EDI. No branch, no call.
// Verified in the function lab (tests/lab/FUN_004285e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004285e0(void* self, void* /*edx*/, uint32_t a) {
    return a - h2::rd<uint32_t>(self, 4);
}

} // namespace h2::impl
