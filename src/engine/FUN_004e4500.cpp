// FUN_004e4500 -- 0x004E4500 -- rigidbody.cpp: build a 12000-byte stack buffer, let 0x004E4960 fill it, publish (buffer pointer, result) in this+0x178 / this+0x17C, run four
// initialisation steps on `this`, and finish with 0x005BBFA0 on the sub-object [[this+0x6E]+8].
//
//   uint32_t __thiscall FUN_004e4500(void* this);   // plain RET, no stack argument
//
//   char buf[0x2EE0];                               // the original: `mov eax,0x2EE0 ; call 0x005A1750` (__chkstk) = the whole frame; buf = [esp+4] after `push esi`
//   r = 0x004E4960(this, buf);                      // __thiscall, RET 4: one stack argument = &buf (the callee may write the whole region, R2)
//   [this+0x178] = &buf;  [this+0x17C] = r;         // a STACK POINTER is stored into the object (valid only while this function runs; same in the original)
//   0x004E52F0(this); 0x004E5420(this); 0x004E5490(this); 0x004E4560(this);     // __thiscall, no stack argument, plain RET; results unused
//   return 0x005BBFA0([[this+0x6E]+8], 0, 0x20);    // __thiscall, RET 8 (pushed 0x20 then 0); EAX = its result in full ([this+0x6E] and [..+8] read after the four calls)
//
// Callee EAX: 0x004E4960 returns only after `mov eax,[esp+0xC]` (both RETs): a full write, stored in full; 0x005BBFA0 writes EAX at 0x005BBFFB on every path (`mov eax,edi`), so a plain
// call is exact for both. The chkstk call of the original is the compiler's own business here (a 12000-byte local array).
// Verified in the function lab (tests/lab/FUN_004e4500.cpp: the stack pointer stored at +0x178 is checked to lie inside the caller's frame range and normalised before the compare).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004e4500(void* self, void* /*edx*/) {
    uint8_t buf[0x2EE0];
    const uint32_t r = h2::callThis<uint32_t>(0x004E4960, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)));
    h2::wr<uint32_t>(self, 0x178, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)));
    h2::wr<uint32_t>(self, 0x17C, r);
    h2::callThis<uint32_t>(0x004E52F0, self);
    h2::callThis<uint32_t>(0x004E5420, self);
    h2::callThis<uint32_t>(0x004E5490, self);
    h2::callThis<uint32_t>(0x004E4560, self);
    return h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(h2::rdp(self, 0x6E), 8), 0u, 0x20u);
}

} // namespace h2::impl
