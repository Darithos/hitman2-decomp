// ZHITMAN2 vtable slot 284 -- 0x0051E670 -- tail-calls one of two getters depending on the byte at this+0x125E.
//
//   uint32_t __thiscall ZHITMAN2_vf284(ZHITMAN2* this);                              // plain RET; EAX = the callee's result
//
// al = this->0x125E (byte);  if (al != 0) return callThis(0x0051E5F0, this);  return callThis(0x004824B0, this);       // both are `jmp rel32` tail calls, ECX = this, no stack args
// The only EAX write before the jumps is `mov al,[ecx+0x125e]` (a partial write); both callees write EAX first (mov eax,[esi]) and on every path to their RET
// (0x0051E5F0: mov eax,[esi+0x281/0xDAC/0xDA8/0xDA4]; 0x004824B0: mov eax,[esi+0x281/0x300/0x2FC/0x308/0x304]), so EAX is the callee's full result.
// Verified in the function lab (tests/lab/ZHITMAN2_vf284.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_vf284(void* self, void* /*edx*/) {
    if (rd<uint8_t>(self, 0x125E) != 0) return h2::callThis<uint32_t>(0x0051E5F0, self);
    return h2::callThis<uint32_t>(0x004824B0, self);
}

} // namespace h2::impl
