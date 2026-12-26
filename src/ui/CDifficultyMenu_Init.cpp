// CDifficultyMenu_Init -- 0x0054DBA0 -- CDifficultyMenu::Init(ZWINDOW* a, DBREAD& b) (source file mainmenu.cpp): run the base menu-window init, show the child window at this+0x6E, then rebuild
// the scaled sub-positions.
//
//   uint32_t __thiscall CDifficultyMenu_Init(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the result of 0x0054BEC0 (all of EAX, see below)
//
//   0x0054BD70(this, a, b);                  // CMenuWindow::Init: __thiscall, two stack arguments (RET 8), reads ECX; result dead
//   child = [this+0x6E]; child->vf48(1);     // `mov edx,[ecx] ; push 1 ; call [edx+0xC0]`: __thiscall, ONE stack argument, result dead (EAX is overwritten by the next callee)
//   return 0x0054BEC0(this);                 // CMenuWindow::ScaleSubpositionsToAspect: __thiscall, no stack argument (RET 0), reads ECX; the result stays in EAX
//
// Arguments: `eax=[esp+8]` is b, pushed first; `ecx=[esp+8]` after `push esi` is a, pushed second: the C order is (this, a, b), as PS2 CDifficultyMenu::Init(ZWINDOW*, DBREAD&) shows.
// Callee-EAX: 0x0054BEC0 starts `sub esp,0x14 ; push esi ; mov esi,ecx ; mov eax,[esi]`: its first EAX write is a full load, so its result never depends on the EAX it was entered with
// (the dead vf48 result): no preload thunk needed. The vcall offset 0xC0 is slot 48 of the child's own vtable (child class not known, no stored vtable to take a slot number from; the
// targets of slot 48 in ZWINDOW/ZWINOBJ/ZWINGROUP all end in RET 4). Referenced only from a vtable slot (data 0x0065BFA8): no direct caller.
// Verified in the function lab (tests/lab/CDifficultyMenu_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CDifficultyMenu_Init(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x0054BD70, self, a, b);
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 48, 1u);
    return h2::callThis<uint32_t>(0x0054BEC0, self);
}

} // namespace h2::impl
