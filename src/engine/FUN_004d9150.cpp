// FUN_004d9150 -- 0x004D9150 -- particle3.cpp: deleting destructor (scalar and vector form) of a class whose destructor body is 0x004E0BB0 (an SEH-framed body, not part of this function).
//
//   void* __thiscall FUN_004d9150(void* this, uint32_t flags);   // RET 4; the flag byte is read from [esp+4] with `mov bl,[esp+8]`: only bits 0..7 count
//
//   if (flags & 2) {                                  // vector form: `this` points at the first element, the element count sits at this-4
//       n = [this-4];
//       0x005A1483(this, 0x65, n, 0x004E0BB0);        // __stdcall, RET 0x10: the vector-destructor iterator (array, element size, count, element destructor)
//       if (flags & 1) 0x004029D0(this - 4);          // operator delete: __cdecl, `push edi ; call ; add esp,4`
//       return this - 4;                              // EAX = this-4 (`mov eax,edi`, all of EAX)
//   }
//   0x004E0BB0(this);                                 // __thiscall, no stack argument, plain RET; its result is not used
//   if (flags & 1) 0x004029D0(this);
//   return this;                                      // EAX = this
//
// EAX is `mov eax,edi` / `mov eax,esi` after the last call, so no callee EAX reaches the result (R1 satisfied by returning the pointer in full).
// Callers: none direct in the dump (vtable slot 0 of the class). Verified in the function lab (tests/lab/FUN_004d9150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004d9150(void* self, void* /*edx*/, uint32_t flags) {
    const uint8_t bl = static_cast<uint8_t>(flags);
    if (bl & 2u) {
        void* const base = static_cast<uint8_t*>(self) - 4;
        const uint32_t n = h2::rd<uint32_t>(base, 0);
        h2::callStd<uint32_t>(0x005A1483, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0x65u, n, 0x004E0BB0u);
        if (bl & 1u) h2::callCdecl<uint32_t>(0x004029D0, base);
        return base;
    }
    h2::callThis<uint32_t>(0x004E0BB0, self);
    if (bl & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
