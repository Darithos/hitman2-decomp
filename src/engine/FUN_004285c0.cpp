// FUN_004285c0 -- 0x004285C0 -- tail-call thunk: `mov ecx,[ecx] ; jmp 0x005B0670` (single caller: FUN_004261F0 at 0x00426232: `mov ecx,[esi+0x14] ; push eax ; call`).
//
//   uint32_t __thiscall FUN_004285c0(void* this, void* a1);     // RET 4: the target's `RET 4` pops the one stack argument; EAX = the target's EAX
//
//   return 0x005B0670(*(void**)this /*ECX = [this]*/, a1);       // __thiscall, RET 4, one stack argument (reads [esp+0x14] after four pushes); it writes the full EAX on every path (`mov eax,[ebp+8]`
//                                                                //   first), so a plain call returns what the original's jump leaves
//
// Direct tail jump (kind `tailjmp`), the target's arity is fixed by its own RET 4. ECX is replaced by the dword it points at.
// Verified in the function lab (tests/lab/FUN_004285c0.cpp; the target is mocked at the jmp site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004285c0(void* self, void* /*edx*/, void* a1) {
    return h2::callThis<uint32_t>(0x005B0670, h2::rdp(self, 0), a1);
}

} // namespace h2::impl
