// FUN_005ef170 -- 0x005EF170 -- sound-engine object vtable slot 110 (vtables 0x00661420 / 0x00661810; no direct caller): resolve a record `a` (a pointer to a tagged record) into an
// address inside the object's block at this+0x4A04.
//
//   uint32_t __thiscall FUN_005ef170(void* this, void* a);        // RET 4; EAX = the full value below (always written)
//
//   base = [this+0x4A04];          if (base == 0) return 0;          // `xor eax,eax`
//   if (a == 0)               return 0;                              // `mov eax,[esp+4] ; test ; jnz` : EAX = a = 0
//   switch ([a]) {                                                   // `mov ecx,[eax] ; dec ecx ; jz / dec ecx ; jz`
//     case 1:  return a;                                             //   EAX = a itself
//     case 2:  off = [a+8]; return off == 0 ? 0 : off + base;         //   `add eax,edx`
//     default: return 0; }                                           //   `xor eax,eax`
//
// Sibling of slot 21 (0x005EF0E0) and slot 113 (0x005EF120). Convention decided from the asm (ECX read first, RET 4, no direct caller: vtable slot only).
// Verified in the function lab (tests/lab/FUN_005ef170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ef170(void* self, void* /*edx*/, void* a) {
    const uint32_t base = h2::rd<uint32_t>(self, 0x4A04);
    if (base == 0) return 0u;
    if (a == nullptr) return 0u;
    const uint32_t kind = h2::rd<uint32_t>(a, 0);
    if (kind == 1u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
    if (kind != 2u) return 0u;
    const uint32_t off = h2::rd<uint32_t>(a, 8);
    if (off == 0) return 0u;
    return off + base;
}

} // namespace h2::impl
