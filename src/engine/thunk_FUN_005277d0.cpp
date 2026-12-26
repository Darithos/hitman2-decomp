// thunk_FUN_005277d0 -- 0x00527E50 -- a 5-byte tail-jump thunk: `jmp 0x005277D0`. Called as `mov esi,ecx; call 0x00527E50` by the scalar deleting destructors FUN_00527D90 / FUN_00527E30: the
// destructor body of the class with vtable 0x006595C0 (0x005277D0 sets the vtable 0x00659538, calls a method on [this+8], and ends with vtable 0x0064B380).
//
//   uint32_t __thiscall thunk_FUN_005277d0(void* this);        // plain RET, no stack argument (the target 0x005277D0 ends in a plain `ret`); EAX = the target's EAX
//
// jmp 0x005277D0                              ; tail jump: the target's `ret` returns to OUR caller
//
// Callee-EAX check: the target starts `push -1 ; push SEH ; mov eax,fs:[0]` (it writes EAX before any path can return), so the result never depends on the entry EAX: no entryEax needed.
// Convention decided from the asm (the target reads ECX first, plain RET) and the two callers (0x00527D93, 0x00527E33: `mov esi,ecx ; call`, nothing pushed).
// Verified in the function lab (tests/lab/thunk_FUN_005277d0.cpp): the target is mocked at the jmp site, ECX and the full EAX are compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_005277d0(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005277D0, self);
}

} // namespace h2::impl
