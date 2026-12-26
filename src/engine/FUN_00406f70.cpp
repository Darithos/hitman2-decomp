// FUN_00406f70 -- 0x00406F70 -- savegame.cpp: deleting destructor (scalar and vector form) of a class whose destructor body is 0x0042ACD0 (`mov [ecx],0x63B6C4 ; jmp 0x0042ACE0`).
//
//   void* __thiscall FUN_00406f70(void* this, uint32_t flags);   // RET 4; the flag byte is read with `mov bl,[esp+8]`: only bits 0..7 count
//
//   if (flags & 2) {                                  // vector form: element count at this-4, element size 0x24
//       n = [this-4];
//       0x005A1483(this, 0x24, n, 0x0042ACD0);        // __stdcall, RET 0x10: the vector-destructor iterator (array, element size, count, element destructor)
//       if (flags & 1) 0x004029D0(this - 4);          // operator delete: __cdecl, `push edi ; call ; add esp,4`
//       return this - 4;                              // EAX = this-4 (`mov eax,edi`)
//   }
//   0x0042ACD0(this);                                 // __thiscall, no stack argument; its result is not used
//   if (flags & 1) 0x004029D0(this);
//   return this;                                      // EAX = this (`mov eax,esi`)
//
// Same shape as FUN_004d9150 (element size and destructor differ). Verified in the function lab (tests/lab/FUN_00406f70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00406f70(void* self, void* /*edx*/, uint32_t flags) {
    const uint8_t bl = static_cast<uint8_t>(flags);
    if (bl & 2u) {
        void* const base = static_cast<uint8_t*>(self) - 4;
        const uint32_t n = h2::rd<uint32_t>(base, 0);
        h2::callStd<uint32_t>(0x005A1483, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0x24u, n, 0x0042ACD0u);
        if (bl & 1u) h2::callCdecl<uint32_t>(0x004029D0, base);
        return base;
    }
    h2::callThis<uint32_t>(0x0042ACD0, self);
    if (bl & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
