// FUN_005561b0 -- 0x005561B0 (saveinv.cpp region, CMenuWindow-derived window: `CMenuWindow::Init(a1,a2)` then read a value from the stream, unnamed) -- initialise the base window, read one
// value from the cursor `a2`, store it at this+0x9C and show the child window at this+0x6E.
//
//   uint32_t __thiscall FUN_005561b0(void* this, uint32_t a1, void* a2);   // RET 8; EAX = the result of the virtual call (see below)
//
//   0x0054BD70(this, a1, a2);            // __thiscall, RET 8 (CMenuWindow::Init per the Ghidra decompile); its result is dead
//   r = 0x005C1430(a2);                  // ECX = a2 (a cursor `char**`), no stack argument, plain RET; reads one value from the stream and advances the cursor; EAX written on every path (`mov eax,edx`)
//   this->0x9C = r;
//   child = *(void**)(this + 0x6E);      // unaligned dword read
//   return child->vtable[0xC0 / 4 = slot 48](1);     // `mov edx,[ecx] ; push 1 ; call [edx+0xC0]`, RET 4 (the targets of slot 48 in the known window classes all pop 4)
//
// The receiver class of the virtual call is unknown (a pointer loaded from the object), so the slot is read from that object's own vtable (byte offset 0xC0, no stored vtable to count
// from). Callee-EAX rule: the targets of slot 48 (0x0043D200 -> tail jmp, 0x004B9640, 0x004BF610, 0x004C20B0, 0x004C40C0) can return without writing EAX, so the call goes through a naked
// thunk that enters with EAX = r (the original's EAX at the call: the result of 0x005C1430, still in EAX after `mov [esi+0x9c],eax`).
// Only a data reference (vtable 0x0065CC30 slot): no direct caller.
// Verified in the function lab (tests/lab/FUN_005561b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; push arg ; mov edx,[ecx] ; call [edx+0xC0] ; ret 12   (__stdcall(obj, eaxIn, arg); the slot target pops its one argument)
__declspec(naked) uint32_t __stdcall FUN_005561b0_Vcall48Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        mov  edx, [ecx]
        call dword ptr [edx + 0xC0]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005561b0(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, a2);
    void* const child = h2::rdp(self, 0x6E);
    h2::wr<uint32_t>(self, 0x9C, r);
    return FUN_005561b0_Vcall48Eax(child, r, 1u);
}

} // namespace h2::impl
