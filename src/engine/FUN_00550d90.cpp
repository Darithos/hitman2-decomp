// FUN_00550d90 -- 0x00550D90 -- a one-argument virtual method of CSoundMenu and CCreditsMenu (slot 35 of the vtables 0x0065C3C8 and 0x0065C488, the addresses their constructors store at
// 0x005520E1 and 0x00552161; no direct caller): when the argument is 0 poke the object returned by this->vf033() through its slot 185, report AL = 0 in every case.
//
//   uint32_t __thiscall FUN_00550d90(void* this, uint32_t a1);    // RET 4; EAX = (a1 or the slot-185 result) with AL cleared (`xor al,al`), bits 8..31 kept
//
//   if (a1 == 0) {
//       o = this->vf033();                // `mov eax,[ecx] ; call [eax+0x84]` (disp 0x84 / 4 = 33, relative to the stored vtable); 0x00530EB0 in every class that stores these vtables
//       r = o->vf185();                   // `mov edx,[eax] ; mov ecx,eax ; call [edx+0x2e4]` (disp 0x2E4 / 4 = 185), no stack argument (plain thiscall, RET 0: it is called exactly like
//                                         // in 0x0054C6C0 and nothing cleans a pushed argument)
//   } else r = a1;                        // `mov eax,[esp+4]` is the only EAX write on this path
//   return r & 0xFFFFFF00;                // `xor al,al`
//
// Callee-EAX (strict rule): r IS our EAX (bits 8..31) and the slot-185 target can return without writing EAX (the targets in data/vtables_raw.json: 0x0043D2D0, 0x004567B0, 0x0047F520,
// 0x00407130, 0x00474650, 0x00473470, 0x004BE000, 0x004BECB0, 0x004BFB40, 0x004C4BC0, 0x00592D10 - not all read). Then EAX is what it was at the call: `mov ecx,eax` does not touch it, so EAX =
// the object o itself. The second call goes through a naked thunk that loads ECX = o, EAX = o and EDX = vtable like the original. The first call's result is only a pointer (the
// receiver), whichever way the slot returns it, and the slot-33 callee (0x00530EB0 `mov ecx,[ecx+0x6e] ; mov eax,[ecx] ; jmp [eax+0x2a8]`) writes EAX before its jump.
// Verified in the function lab (tests/lab/FUN_00550d90.cpp), the slot-185 mock being a naked EAX pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, ecx ; mov edx,[eax] ; call [edx+0x2E4]   -- slot 185 of the object, entered with EAX = the object like the original (no stack argument).
__declspec(naked) uint32_t __stdcall FUN_00550d90_CallVf185(uint32_t /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 2E4h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00550d90(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 != 0u) return a1 & 0xFFFFFF00u;
    const uint32_t obj = h2::vcall<uint32_t>(self, 33);
    return FUN_00550d90_CallVf185(obj) & 0xFFFFFF00u;
}

} // namespace h2::impl
