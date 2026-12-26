// FUN_005eab10 -- 0x005EAB10 -- SDL engine: zero a 3-dword record (constructor-like); the stack argument is never read. Returns this.
//
//   void* __thiscall FUN_005eab10(void* this, uint32_t /*ignored*/);      // RET 4; callers 0x005EA4DA / 0x005EA51E / 0x005EA560 (setSignature)
//
//   [this] = [this+4] = [this+8] = 0 ;  return this ;                     // `mov eax,ecx ; xor ecx,ecx ; mov [eax],ecx ; ...`: EAX = this (all of EAX)
// Verified in the function lab (tests/lab/FUN_005eab10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005eab10(void* self, void* /*edx*/, uint32_t /*ignored*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    return self;
}

} // namespace h2::impl
