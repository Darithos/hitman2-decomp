// CLevelControl71_Command -- 0x00501F50 -- CLevelControl71::Command(command word, arg): when the low word of the command equals the word at this+0x266, do nothing and return 0; otherwise
// tail-jump to the base-class handler 0x005063E0 with the same two arguments. Only a vtable data reference (0x006567FC): the convention comes from the asm (ECX = this read first, two
// stack arguments, `ret 8` on the local path and the tail callee's `ret 8`).
//
//   uint32_t __thiscall CLevelControl71_Command(void* this, uint32_t command, uint32_t arg);   // RET 8; EAX = 0 (local path) or the base handler's EAX
//
//   if ((uint16_t)command == *(uint16_t*)(this+0x266)) return 0;
//   return 0x005063E0(this, command, arg);              // `mov [esp+4],eax ; jmp 0x005063E0`: the stack slot is rewritten with the value it already holds; __thiscall, RET 8
//
// Tail jump (R9) written as a call: the callee 0x005063E0 runs `xor eax,eax` before each of its 16 `ret 8` (EAX = 0 on every path, all of EAX) and reads no EDX, so neither a preload thunk
// nor entryEax is needed, and the callee's `ret 8` pops the same bytes as the original's would.
// Verified in the function lab (tests/lab/CLevelControl71_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl71_Command(void* self, void* /*edx*/, uint32_t command, uint32_t arg) {
    if (static_cast<uint16_t>(command) == h2::rd<uint16_t>(self, 0x266)) return 0u;
    return h2::callThis<uint32_t>(0x005063E0, self, command, arg);
}

} // namespace h2::impl
