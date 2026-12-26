// ZLNKWHANDS vtable slot 110 -- 0x00480730 -- read the object from a property stream: base read 0x0046F810, then (if the next record is type 3) skip it and, if the one after is type 4, read a dword into +0x58.
//
//   uint32_t __thiscall ZLNKWHANDS_vf110(ZLNKWHANDS* this, void* stream);                // RET 4; EAX = see below (callers may read it)
//
//   callThis(0x0046F810, this, stream)                  base read (ZCTRLIKLNKOBJ_vf110, RET 4); result dead (0x005BF8E0 overwrites EAX next)
//   t1 = callThis(0x005BF8E0, stream)                   record type of the stream (AL; the routine writes ALL of EAX on every path: 0xFF / (ptr & ~0xFF)|type)
//   if ((t1 & 0xFF) != 3) return t1;                    EAX of the original on this path = the first 0x005BF8E0 result
//   callThis(0x005C0460, stream, &loc, 1)               read one int into a 4-byte local (the original's `push ecx` slot, whose initial content is the ECX at entry = this); result dead
//   t2 = callThis(0x005BF8E0, stream)
//   eaxIn = t2
//   if ((t2 & 0xFF) == 4) {                             `cmp al,4`
//       slot = stream; eaxIn = callThis(0x005C06F0, stream, &slot)    the original passes the address of its own STACK ARGUMENT slot (`lea ecx,[esp+0x10]`); the callee writes 4 bytes there
//       *(uint32_t*)(this + 0x58) = slot                              `mov edx,[esp+0x10]` re-reads the argument slot after the call
//   }
//   return 0x005BF900(stream) with EAX preloaded = eaxIn
//
// EAX AT THE RET (callee-EAX rule): the last call is 0x005BF900, which does not always write EAX: when the current record byte is 0xFF it returns after `mov al,[edx]` only, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF (and on a looped path the high bytes of the previous table value). Its entry EAX in the original is the result of the immediately preceding call
// (0x005C06F0 on the type-4 path, the second 0x005BF8E0 otherwise; nothing between them writes EAX). So the call goes through a naked thunk that preloads ECX and EAX
// (ZLNKWHANDS_vf110_CallEax0). 0x005BF8E0 and 0x005C06F0 write all of EAX on every path (read in the asm), so their results are plain call results.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0046F810, self, stream);
    const uint32_t t1 = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((t1 & 0xFFu) != 3u) return t1;
    uint32_t loc = u32(self);                                   // the original's `push ecx` slot (junk = this)
    h2::callThis<uint32_t>(0x005C0460, stream, &loc, 1u);
    const uint32_t t2 = h2::callThis<uint32_t>(0x005BF8E0, stream);
    uint32_t eaxIn = t2;
    if ((t2 & 0xFFu) == 4u) {
        uint32_t slot = u32(stream);                            // the stack argument slot itself
        eaxIn = h2::callThis<uint32_t>(0x005C06F0, stream, &slot);
        wr<uint32_t>(self, 0x58, slot);
    }
    return ZLNKWHANDS_vf110_CallEax0(h2::resolveCall(0x005BF900), u32(stream), eaxIn);
}

} // namespace h2::impl
