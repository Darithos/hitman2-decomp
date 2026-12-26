// CEndCredits_Command -- 0x00551260 -- optionsmenu.cpp: command handler of the end-credits window. a1 is a command id (only the low word is used), a2 a command record.
//
//   uint32_t __thiscall CEndCredits_Command(void* this, uint32_t a1, void* a2);   // RET 8; EAX = 0 on every path (`xor eax,eax`, full)
//
//   if ((uint16_t)a1 == *(uint16_t*)(this + 0x9C)) { this.vf33().vf184(this[0x6E]); return 0; }      // slots from [this]: +0x84 = 33 (no argument), the result's +0x2E0 = 184 (one argument)
//   if ((uint16_t)a1 == 0x8000 && (uint8_t)this.vf34(a2)) a2[0x10] = 1;                               // +0x88 = 34, one argument; only AL of the result is tested
//   return 0;
//
// Callee-EAX rule: the vf34 result is only tested through AL; EAX at that call is AX = 0x8000 plus the caller's upper 16 bits (junk; only AL is read), so AL = 0 at entry: a callee that leaves EAX untouched means "false".
// The call therefore goes through a naked preload thunk (EAX = 0x8000); the lab mock is a naked pass-through. The vf33 result is used as a pointer and the vf184 result is dropped (EAX is then
// cleared), so those two are plain virtual calls. No vtable data exists for this class (the stored vtable of the sibling constructors is 0x0063F508 for the options-menu family); the
// slot numbers are displacement/4 of the call. a1's upper half is ignored (`mov ax,[esp+4]`). The byte store a2[0x10] uses `mov byte ptr`.
// Verified in the function lab (tests/lab/CEndCredits_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,0x8000 ; mov edx,[ecx] ; push a2 ; call [edx+0x88]     (EAX = AX = 0x8000 at the call)
__declspec(naked) uint32_t __stdcall CEndCredits_Command_Vf34(void* /*this*/, void* /*a2*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, 0x8000
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x88]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CEndCredits_Command(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    const uint16_t id = static_cast<uint16_t>(a1);
    if (id == h2::rd<uint16_t>(self, 0x9Cu)) {
        void* const obj = h2::vcall<void*>(self, 33u);
        h2::vcall<uint32_t>(obj, 184u, h2::rd<uint32_t>(self, 0x6Eu));
        return 0u;
    }
    if (id == 0x8000u) {
        const uint32_t r = CEndCredits_Command_Vf34(self, a2);
        if ((r & 0xFFu) != 0u) h2::wr<uint8_t>(a2, 0x10u, 1u);
    }
    return 0u;
}

} // namespace h2::impl
