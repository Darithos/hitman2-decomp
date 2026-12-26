// FUN_00457c40 -- 0x00457C40 -- assign an 8-byte by-value argument to the member at this+0x14 (copy-assign with a self-assignment check on the ADDRESS of the stack argument).
//
//   uint32_t __thiscall FUN_00457c40(void* this, uint32_t a, uint32_t b);       // RET 8: the two dwords are one 8-byte struct passed by value (callers 0x0045E106 / 0x0045E294: `mov ecx,ebx ; call`)
//
//   if (this+0x14 != &a) { [this+0x14] = a; [this+0x18] = b; return b; }          // the normal path: EAX = b
//   else                 { [this+0x18] = b; return this+0x14; }                   // the member IS the argument slot (never happens with a real caller): EAX = this+0x14
//
// `lea edx,[esp+4]` is the address of the first stack argument: here `&a` (the incoming argument slot of this very call, not a copy).
// Verified in the function lab (tests/lab/FUN_00457c40.cpp; the alias path is driven through a naked thunk that places `this` at argument-slot - 0x14). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00457c40(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    uint8_t* const member = static_cast<uint8_t*>(self) + 0x14;
    if (member != reinterpret_cast<uint8_t*>(&a)) {
        h2::wr<uint32_t>(member, 0, a);
        h2::wr<uint32_t>(self, 0x18, b);
        return b;
    }
    h2::wr<uint32_t>(self, 0x18, b);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(member));
}

} // namespace h2::impl
