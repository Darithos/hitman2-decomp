// FUN_0054f3f0 -- 0x0054F3F0 -- Init(ZWINDOW* a, DBREAD& b) of a menu class of optionsmenu.cpp (the ReadInput helper 0x0054F3A0 stores into +0xDC/+0xD8/+0xD4: the sound menu; the name is not
// established, the source file is by the assignment): base menu-window init, read the settings, show the child window at this+0x6E, rescale the sub-positions.
//
//   uint32_t __thiscall FUN_0054f3f0(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the result of 0x0054BEC0 (all of EAX, see below)
//
//   0x0054BD70(this, a, b);                  // CMenuWindow::Init: __thiscall, two stack arguments (RET 8), reads ECX; result dead
//   0x0054F3A0(this, b);                     // __thiscall, ONE stack argument (RET 4), reads ECX; result dead
//   child = [this+0x6E]; child->vf48(1);     // `mov edx,[ecx] ; push 1 ; call [edx+0xC0]`: __thiscall, ONE stack argument, result dead
//   return 0x0054BEC0(this);                 // __thiscall, no stack argument (RET 0), reads ECX; the result stays in EAX
//
// Argument order: as CDifficultyMenu_Init / COptionsMenu_Init (`eax=[esp+4]` = a pushed second, `edi=[esp+0x10]` = b pushed first).
// Callee-EAX: 0x0054BEC0 starts `sub esp,0x14 ; push esi ; mov esi,ecx ; mov eax,[esi]`: its first EAX write is a full load, so its result never depends on the entry EAX (the dead vf48
// result): no preload thunk needed. 0xC0/4 = 48 is the plain byte offset in the child's own vtable (class unknown; the slot-48 targets of ZWINDOW/ZWINOBJ/ZWINGROUP all end in RET 4).
// Referenced only from a vtable slot (data 0x0065C388): no direct caller.
// Verified in the function lab (tests/lab/FUN_0054f3f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0054f3f0(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x0054BD70, self, a, b);
    h2::callThis<uint32_t>(0x0054F3A0, self, b);
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 48, 1u);
    return h2::callThis<uint32_t>(0x0054BEC0, self);
}

} // namespace h2::impl
