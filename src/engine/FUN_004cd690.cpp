// FUN_004cd690 -- 0x004CD690 -- doors.cpp: drain the embedded list object at this+0x6B: for every element the iterator yields call 0x004029D0 on its second dword, then call vf3 of the list.
//
//   uint32_t __thiscall FUN_004cd690(void* this);   // plain RET, no stack args; EAX = the result of the final vf3 call (`call [vt+0xC]`), full EAX
//
//   m = this + 0x6B;                       // `lea esi,[ecx+0x6b]; test esi,esi; jz` : the jz is taken only for this == -0x6B (never)
//   m.vf18(&it);                           // call [vt+0x48], one stack arg, the original reserves 12 bytes for it (sub esp,0xC)
//   while ((r = m.vf21(&it)) != 0)         // call [vt+0x54]; EAX at the call = &it (`lea eax,[esp+4]` ; push eax) ; the first test is the same code
//       cdecl 0x004029D0([r+4]);           // RET (plain) + `add esp,4` by the caller: cdecl, ecx not read
//   return m.vf3();                        // call [vt+0xC], no stack args; EAX at the call = 0 (the loop exit tested it zero)
//
// Callee-EAX: vf18 / vf21 / vf3 are virtual; all three go through naked preload thunks (EAX = vtable ptr / &it / 0 like the original; vf21 can return &it when it writes nothing).
// Verified in the function lab (tests/lab/FUN_004cd690.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) void __stdcall CD690_Call18(void* /*m*/, void* /*it*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x48]
        ret  8
    }
}
// mov edx,[esi] ; lea eax,[esp+4] ; push eax ; mov ecx,esi ; call [edx+0x54]   (EAX = &it at the call)
__declspec(naked) uint32_t __stdcall CD690_Call21(void* /*m*/, void* /*it*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x54]
        ret  8
    }
}
// mov edx,[esi] ; mov ecx,esi ; call [edx+0xC]   (EAX = 0 at the call: the loop exit)
__declspec(naked) uint32_t __stdcall CD690_Call3(void* /*m*/) {
    __asm {
        mov  ecx, [esp + 4]
        xor  eax, eax
        mov  edx, [ecx]
        call dword ptr [edx + 0xC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004cd690(void* self, void* /*edx*/) {
    uint32_t it[3];
    void* const m = reinterpret_cast<uint8_t*>(self) + 0x6B;
    CD690_Call18(m, it);
    uint32_t r = CD690_Call21(m, it);
    while (r != 0u) {
        h2::callCdecl<uint32_t>(0x004029D0, h2::rd<uint32_t>(reinterpret_cast<void*>(r), 4));
        r = CD690_Call21(m, it);
    }
    return CD690_Call3(m);
}

} // namespace h2::impl
