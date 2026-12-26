// FUN_004ef8d0 -- 0x004EF8D0 -- ZHM2ScopeCamera method (hm2scopecamera.cpp; no direct caller, vtable slot): read five packed values of the stream object `src` into this.
//
//   uint32_t __thiscall FUN_004ef8d0(void* this, uint32_t a0, void* src);      // RET 8; a0 is never read; EAX = the result of the last 0x005C1530 call with only AX written
//
//   [this+0x7A] = 0x005C1430(src);   [this+0x76] = 0x005C1430(src);   [this+0x7E] = 0x005C1430(src);       // __thiscall, ECX = src, no stack argument (plain RET); writes all of EAX (`mov eax,edx`)
//   r4 = 0x005C1530(src);  *(uint16_t*)(this+0x9A) = (uint16_t)r4;                                          // same convention; writes only AX (`mov ax,dx`)
//   r5 = 0x005C1530(src);  *(uint16_t*)(this+0x9C) = (uint16_t)r5;
//   return r5;                                                                                              // EAX at `ret 8` = the second 0x005C1530 result
//
// The second argument is `src` (`mov edi,[esp+0x10]`), the first (`[esp+0xC]`) is dead: RET 8. Callee-EAX (R1): 0x005C1530 writes ONLY AX, so bits 16..31 of its result are EAX at the call: the
// third 0x005C1430 result for the first call, r4 for the second (nothing in between touches EAX). Both calls go through a naked thunk that loads ECX and EAX like the original; the lab mock is a
// naked pass-through that sometimes writes only AX.
// The stores to +0x9A / +0x9C are 16-bit (`mov word ptr [esi+..],ax`). PS2 twin: none (no .ps2.c).
// Verified in the function lab (tests/lab/FUN_004ef8d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,obj ; mov eax,eaxIn ; call edx ; ret 12   (callee: __thiscall with no stack argument, entered with the given EAX)
__declspec(naked) uint32_t __stdcall F8D0_CallEax(uintptr_t /*fn*/, void* /*ecx*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004ef8d0(void* self, void* /*edx*/, uint32_t /*a0*/, void* src) {
    h2::wr<uint32_t>(self, 0x7A, h2::callThis<uint32_t>(0x005C1430, src));
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1430, src));
    const uint32_t r3 = h2::callThis<uint32_t>(0x005C1430, src);
    h2::wr<uint32_t>(self, 0x7E, r3);
    const uint32_t r4 = F8D0_CallEax(h2::resolveCall(0x005C1530), src, r3);
    h2::wr<uint16_t>(self, 0x9A, static_cast<uint16_t>(r4));
    const uint32_t r5 = F8D0_CallEax(h2::resolveCall(0x005C1530), src, r4);
    h2::wr<uint16_t>(self, 0x9C, static_cast<uint16_t>(r5));
    return r5;
}

} // namespace h2::impl
