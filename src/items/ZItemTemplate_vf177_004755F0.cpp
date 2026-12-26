// ZItemTemplate vtable slot 177 (override at 0x004755F0) -- a bare tail jump to 0x00472F40.
//
//   uint32_t __thiscall ZItemTemplate_vf177_004755F0(ZItemTemplate* this, uint32_t a1);   // RET 4 (the callee's); EAX = the callee's result
//
// return callThis(0x00472F40, this, a1);      // `jmp 0x00472f40`, ECX = this, one stack argument (callee RET 4)
// 0x00472F40 writes EAX (mov eax,[ecx]) before it ever reads it, so the entry EAX is no input; its result is returned in full.
// Verified in the function lab (tests/lab/ZItemTemplate_vf177_004755F0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplate_vf177_004755F0(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x00472F40, self, a1);
}

} // namespace h2::impl
