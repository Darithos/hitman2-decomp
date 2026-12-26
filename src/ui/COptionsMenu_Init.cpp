// COptionsMenu_Init -- 0x0054F1B0 -- COptionsMenu::Init(ZWINDOW* a, DBREAD& b) (source file optionsmenu.cpp): base menu-window init, read the options from the stream, show the child window at this+0x6E.
//
//   uint32_t __thiscall COptionsMenu_Init(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the result of the last virtual call (see below)
//
//   0x0054BD70(this, a, b);                  // CMenuWindow::Init: __thiscall, two stack arguments (RET 8), reads ECX; result dead
//   0x0054F1E0(this, b);                     // COptionsMenu::ReadInput: __thiscall, ONE stack argument (RET 4); its result is EAX at the next call (nothing touches EAX before it)
//   child = [this+0x6E]; return child->vf48(1);      // `mov edx,[ecx] ; push 1 ; call [edx+0xC0]`: __thiscall, ONE stack argument; the result stays in EAX
//
// Argument order: `eax=[esp+4]` is a (pushed second), `edi=[esp+0x10]` is b (pushed first): the C order is (this, a, b), as PS2 COptionsMenu::Init(ZWINDOW*, DBREAD&) shows.
// Callee-EAX: the final call is virtual on a loaded pointer (class unknown): it goes through a naked preload thunk that enters the callee with EAX = ReadInput's result, like the original
// (the targets of slot 48 in ZWINDOW/ZWINOBJ/ZWINGROUP all end in RET 4; the child's own vtable is not tied to a stored vtable, so 0xC0/4 = 48 is the plain byte offset).
// 0x0054F1E0 writes all of EAX on every path (its last call 0x005C1430 does). Referenced only from a vtable slot (data 0x0065C2C8): no direct caller.
// Verified in the function lab (tests/lab/COptionsMenu_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall COptionsMenu_Init_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t COptionsMenu_Init_slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t COptionsMenu_Init_bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall COptionsMenu_Init(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x0054BD70, self, a, b);
    const uint32_t r = h2::callThis<uint32_t>(0x0054F1E0, self, b);
    const void* child = h2::rdp(self, 0x6E);
    return COptionsMenu_Init_CallEax1(COptionsMenu_Init_slotFn(child, 48), COptionsMenu_Init_bits(child), r, 1u);
}

} // namespace h2::impl
