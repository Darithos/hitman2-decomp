// FUN_005d5f90 -- 0x005D5F90 -- (scriptdll) build a temporary string object from the C string a1 (0x005D60A0 constructs it into a 12-byte stack buffer) and forward it BY VALUE, followed by the other
// five arguments, to 0x005E5080 on the object [[[this+0xC]+4]] (a thin "string-argument" overload of a script-dll method; vtable slot 15 of the vtable at 0x00661020, entry 0x0066105C).
//
//   uint32_t __thiscall FUN_005d5f90(void* this, const char* a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18, ECX = this (kept in ESI), six stack arguments
//
//   uint32_t tmp[3]; cell = &tmp;                       // `sub esp,0xC ; mov ecx,esp ; mov [esp+0x3C],esp`: the original stores the buffer address into the caller's own 6th argument slot
//   0x005D60A0(ECX = tmp, a1, &cell);                   // __thiscall, RET 8: string constructor from a C string (writes the three words tmp[0..2]; its second stack argument is never read)
//   r = [[[this+0xC]+4]];                               // `mov ecx,[esi+0xC] ; mov edx,[ecx+4] ; mov ecx,[edx]`
//   return 0x005E5080(ECX = r, tmp[0], tmp[1], tmp[2], a2, a3, a4, a5, a6);   // __thiscall, RET 0x20: the 12-byte string by value (3 dwords) then the five arguments, ascending, as pushed
//
// EAX = the result of the last call in full: 0x005E5080 ends `call 0x005D6260` (the string destructor, which writes EAX first on every path: `sub eax,edx` / the result of a call), so the
// result does not depend on the entry EAX and a plain call is exact. The overwritten caller slot (the original clobbers its own 6th stack argument with &tmp) is dead after `ret 0x18` and is not
// reproduced; the pointer passed as the second argument of 0x005D60A0 is compared only by content in the lab (the callee never reads it). R2: the buffer is 12 bytes like the original's `sub esp,0xC`.
// Callers: only the vtable slot (no direct caller). Size 69 as in the assignment. Verified in the function lab (tests/lab/FUN_005d5f90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5f90(void* self, void* /*edx*/, const char* a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t tmp[3];
    uint32_t cell = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tmp));
    h2::callThis<uint32_t>(0x005D60A0, tmp, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&cell)));
    void* const recv = h2::rdp(h2::rdp(h2::rdp(self, 0xC), 4), 0);
    return h2::callThis<uint32_t>(0x005E5080, recv, tmp[0], tmp[1], tmp[2], a2, a3, a4, a5, a6);
}

} // namespace h2::impl
