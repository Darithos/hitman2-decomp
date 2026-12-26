// CNewGameMenu_Init -- 0x0054DCE0 -- mainmenu.cpp: initialise the new-game menu: run the base-class initialiser, read two packed values from the source object a2 into this+0x9C and this+0xA0, tell
// the list object this[0x6E] (vf48, argument 1) and finish with 0x0054BEC0.
//
//   uint32_t __thiscall CNewGameMenu_Init(void* this, uint32_t a1, void* a2);   // RET 8; EAX = the result of the last call (0x0054BEC0)
//
//   f54BD70(this, a1, a2);                         // __thiscall, RET 8 (read from its asm), result ignored
//   this[0x9C] = f5C1430(a2);                      // 0x005C1430: __thiscall(ECX = a2), no stack argument, `mov eax,edx` at every exit (EAX written in full)
//   this[0xA0] = f5C1430(a2);
//   this[0x6E].vf48(1);                            // call [vt+0xC0], slot 48, one argument; EAX at the call = the second 0x005C1430 result (stored to this+0xA0, still in EAX)
//   return f54BEC0(this);                          // __thiscall, plain RET; its asm ends in `fnstsw ax` / calls and writes only parts of EAX on some paths: the callee-EAX rule applies,
//                                                  // EAX at the call is the vf48 result
//
// Callee-EAX rule: both the vf48 call (EAX at the call = the second 0x005C1430 result) and the final direct call (EAX at the call = the vf48 result) go through naked preload thunks; the lab mocks
// are naked pass-throughs. The final thunk resolves 0x0054BEC0 through h2::resolveCall (ECX and EAX preserved) like src/engine/FUN_004cc740.cpp so the lab can mock it. Slot 48 = 0xC0/4 read from
// the list object's vtable (class unknown, no vtable data); its arity (one argument) comes from the push.
// Verified in the function lab (tests/lab/CNewGameMenu_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CNewGameMenu_Init_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// mov ecx,[this+0x6E] ; mov edx,[ecx] ; push 1 ; call [edx+0xC0]     (EAX = eaxIn at the call)
__declspec(naked) uint32_t __stdcall CNewGameMenu_Init_Vf48(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 1
        call dword ptr [edx + 0xC0]
        ret  8
    }
}
// mov ecx,this ; call 0x0054BEC0     (EAX = eaxIn at the call)
__declspec(naked) uint32_t __stdcall CNewGameMenu_Init_Call54BEC0(void* /*this*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x0054BEC0
        call CNewGameMenu_Init_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall CNewGameMenu_Init(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    h2::callThis<uint32_t>(0x0054BD70u, self, a1, reinterpret_cast<uint32_t>(a2));
    h2::wr<uint32_t>(self, 0x9Cu, h2::callThis<uint32_t>(0x005C1430u, a2));
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1430u, a2);
    h2::wr<uint32_t>(self, 0xA0u, r2);
    const uint32_t r48 = CNewGameMenu_Init_Vf48(h2::rdp(self, 0x6Eu), r2);
    return CNewGameMenu_Init_Call54BEC0(self, r48);
}

} // namespace h2::impl
