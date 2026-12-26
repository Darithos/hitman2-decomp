// FUN_004d8e60 -- 0x004D8E60 -- particle.h: compiler-generated "vector deleting destructor" of a 4-byte-element class (it has no code xref: it is reached through a vtable only). The argument is
// the delete flags byte (only its low byte is read: `mov bl,[esp+8]`).
//
//   uint32_t __thiscall FUN_004d8e60(void* this, uint32_t flags);   // RET 4; EAX = the block start: this - 4 when (flags & 2), otherwise this (full EAX on every path)
//
//   if (flags & 2) {                                  // array form: the element count is stored at this-4
//       n = [this-4];  block = this - 4;
//       0x005A1483(this, 4, n, 0x004D8E20);           // __stdcall, RET 16: vector destructor iterator (elem size 4, count n, element dtor 0x004D8E20)
//       if (flags & 1) 0x004029D0(block);             // __cdecl, plain RET (operator delete)
//       return block;
//   }
//   [this] = 0x00653A44;                              // the class's own vtable
//   if (flags & 1) 0x004029D0(this);
//   return this;
// Calls resolved through h2::callStd / callCdecl (mockable in the lab). The results of the calls never reach EAX (overwritten by `mov eax,edi/esi`). Callee arities from the callees' own asm
// (0x005A1483 RET 16 per .calls.txt; 0x004029D0 plain RET with `add esp,4` at both sites). No global touched. Verified in the function lab (tests/lab/FUN_004d8e60.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d8e60(void* self, void* /*edx*/, uint32_t flags) {
    const uint8_t bl = static_cast<uint8_t>(flags);
    if (bl & 2u) {
        const uint32_t n = h2::rd<uint32_t>(static_cast<const uint8_t*>(self) - 4, 0);
        const uint32_t block = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) - 4u;
        h2::callStd<uint32_t>(0x005A1483, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 4u, n, 0x004D8E20u);
        if (bl & 1u) h2::callCdecl<uint32_t>(0x004029D0, block);
        return block;
    }
    h2::wr<uint32_t>(self, 0, 0x00653A44u);
    if (bl & 1u) h2::callCdecl<uint32_t>(0x004029D0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
