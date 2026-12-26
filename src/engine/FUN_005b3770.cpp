// FUN_005b3770 -- 0x005B3770 -- set a boolean property from a string: parse the string with atoi and store (value != 0) as a byte at [this+0x104]; with no string, return the dword stored
// at (this->vf1())  (the sub-object at this+4) instead.
//
//   uint32_t __thiscall FUN_005b3770(void* this, const char* text);      // RET 4; slot 4 of the class with vtable 0x0065F37C (no direct caller)
//
//   if (text != 0) {
//       r = 0x005A1371(text);                            // atoi: __cdecl, one stack argument (`add esp,4` after it), result in EAX
//       p = [this+0x104];                                // re-read AFTER the call
//       *(uint8_t*)p = (r != 0);                         // `test eax,eax ; setnz al ; mov [ecx],al`
//       return (r & 0xFFFFFF00) | (r != 0);              // only AL is written: EAX keeps atoi's upper 24 bits
//   }
//   o = this->vf1();                                     // `mov edx,[esi] ; mov ecx,esi ; call [edx+4]` (slot 1 = 0x005B34F0 in every class of this block: `lea eax,[ecx+4]`, no argument)
//   return 0x005B3060(o);                                // __thiscall, no stack argument: `mov eax,[ecx] ; ret` (writes all of EAX)
//
// EAX AT THE RET: on the string path (atoi's result with AL replaced by 0/1; declared uint32_t, NOT bool); on the other path the full result of 0x005B3060, which always writes EAX.
// Verified in the function lab (tests/lab/FUN_005b3770.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3770(void* self, void* /*edx*/, const char* text) {
    if (text != nullptr) {
        const uint32_t r = h2::callCdecl<uint32_t>(0x005A1371, text);
        void* const p = h2::rdp(self, 0x104);
        const uint32_t al = (r != 0u) ? 1u : 0u;
        h2::wr<uint8_t>(p, 0, static_cast<uint8_t>(al));
        return (r & 0xFFFFFF00u) | al;
    }
    const uint32_t o = h2::vcall<uint32_t>(self, 1);
    return h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(o)));
}

} // namespace h2::impl
