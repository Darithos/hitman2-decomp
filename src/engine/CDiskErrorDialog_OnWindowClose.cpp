// CDiskErrorDialog_OnWindowClose -- 0x00552410 -- optionsmenu.cpp: the disk-error dialog was closed: run 0x0041CD80 on the engine object (g_pSysInterface+0x98), fetch the object 0x00422260 returns
// (it only loads the global [0x006A8C84]), call its virtual method at +0x9C (slot 39) with (0x006849B0, 2) and hand the result to 0x0041CC70 on the engine object again.
//
//   uint32_t __thiscall CDiskErrorDialog_OnWindowClose(void* this, uint32_t a1, uint32_t a2);   // RET 8; neither argument nor ECX is read; EAX = (result of 0x0041CC70) & 0xFFFFFF00 (`xor al,al`)
//
//   eng = g_pSysInterface->0x98;  f41CD80(eng);                        // __thiscall, no stack argument, result ignored
//   eng = g_pSysInterface->0x98;  obj = f422260(eng);                  // 6 bytes `mov eax,[0x6A8C84] ; ret`, ignores ECX (the original leaves ECX = eng there)
//   r = obj->vf39(0x006849B0 /* address of a .data string/global, passed as is */, 2);   // callee-EAX rule: EAX at the call is obj, so the call goes through a naked preload thunk
//   eng = g_pSysInterface->0x98;  return f41CC70(eng, r) & 0xFFFFFF00;   // 0x0041CC70: RET 4, writes EAX in full on both exits (`xor eax,eax` / `mov eax,esi`)
//
// The global g_pSysInterface (0x006A8C64) is re-read before each of the three uses, as the original does (`mov eax,[g]` / `mov ecx,[g]` each time). The slot-39 receiver's class is unknown; the arity
// (two stack arguments) is read from the pushes. Vtable slot read from the object 0x00422260 returns, not from a stored vtable.
// Verified in the function lab (tests/lab/CDiskErrorDialog_OnWindowClose.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,obj ; mov edx,[ecx] ; push 2 ; push 0x6849B0 ; call [edx+0x9C]   (EAX = obj at the call)
__declspec(naked) uint32_t __stdcall CDiskErrorDialog_OnWindowClose_Vf39(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push 2
        push 0x006849B0
        call dword ptr [edx + 0x9C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CDiskErrorDialog_OnWindowClose(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    h2::callThis<uint32_t>(0x0041CD80u, h2::rdp(h2::gp(0x006A8C64u), 0x98u));
    void* const obj = h2::callThis<void*>(0x00422260u, h2::rdp(h2::gp(0x006A8C64u), 0x98u));
    const uint32_t r = CDiskErrorDialog_OnWindowClose_Vf39(obj);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0041CC70u, h2::rdp(h2::gp(0x006A8C64u), 0x98u), r);
    return r2 & 0xFFFFFF00u;
}

} // namespace h2::impl
