// CSaveErrorDialog_Init -- 0x00558520 -- saveloadmenups2.cpp: initialise the dialog from two arguments: run the base initialiser, tell the object at this[0x6E] (vf48, one argument 1), and store the
// two "is non-zero" flags of 0x005C1330(a2) in this[0x9F] and this[0xA0] (bytes), then run 0x0054BEC0 on this.
//
//   uint32_t __thiscall CSaveErrorDialog_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of 0x0054BEC0 (callee-EAX rule, see below)
//
//   0x0054BD70(this, a1, a2);                         // __thiscall, RET 8 (callee's own `RET 8`)
//   this[0x6E]->vf48(1);                              // call [vt+0xC0] = slot 48, one stack argument (the only push; nothing else consumes it), result ignored
//   r1 = 0x005C1330(ECX = a2);  this->byte[0x9F] = (r1 != 0);     // `test eax,eax ; setnz al` ; __thiscall with ECX = the argument a2 (read as a value), plain RET
//   r2 = 0x005C1330(ECX = a2);  this->byte[0xA0] = (r2 != 0);     // second call (the result may differ), `setnz cl` leaves EAX = r2
//   return 0x0054BEC0(this);                          // __thiscall, plain RET, EAX preloaded with r2
//
// Callee-EAX rule: EAX at the 0x0054BEC0 call is r2 (`setnz cl` does not touch EAX) and the callee (161 bytes) may leave EAX unwritten on a path, so that call goes through a naked preload thunk
// (ResEdx pattern: the original function address is resolved by h2::resolveCall so the lab can mock it) that enters it with ECX = this and EAX = r2; the lab mock is a naked pass-through.
// Verified in tests/lab/CSaveErrorDialog_Init.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CSaveErrorDialog_Init_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall CSaveErrorDialog_Init_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call CSaveErrorDialog_Init_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,this ; mov eax,r2 ; call 0x0054BEC0
__declspec(naked) uint32_t __stdcall CSaveErrorDialog_Init_Last(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push 0x0054BEC0
        call CSaveErrorDialog_Init_ResEdx
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall CSaveErrorDialog_Init(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0054BD70u, self, a1, a2);
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 48, 1u);
    void* const ecxArg = reinterpret_cast<void*>(static_cast<uintptr_t>(a2));
    const uint32_t r1 = h2::callThis<uint32_t>(0x005C1330u, ecxArg);
    h2::wr<uint8_t>(self, 0x9F, r1 != 0u ? 1 : 0);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1330u, ecxArg);
    h2::wr<uint8_t>(self, 0xA0, r2 != 0u ? 1 : 0);
    return CSaveErrorDialog_Init_Last(self, r2);
}

} // namespace h2::impl
