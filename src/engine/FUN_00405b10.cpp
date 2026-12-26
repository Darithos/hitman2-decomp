// FUN_00405b10 -- 0x00405B10 -- configreader.cpp (census r1225, no Ghidra function): virtual method (refs: vtable table 0x0063B630, slot dword 0x0063B694 = slot 25 of 0x0063B630).
// AND of two flags: this->0x00404450() and g_pSysInterface->vf86().
//
//   uint32_t __thiscall FUN_00405b10(void* this);   // plain RET, no stack argument; ECX is not read here but handed on unchanged to 0x00404450 (which reads it: `mov esi,ecx`): thiscall
//
//   b = (uint8_t)0x00404450(this);                  // direct call, thiscall, RET (0x00404450 pops nothing); only AL is used
//   r = g_pSysInterface->vf86();                    // call [vt+0x158], no stack argument; g_pSysInterface (0x006A8C64) read AFTER the first call
//   return (r & 0xFFFFFF00) | (r & b & 0xFF);       // `and al,bl`
//
// Callee-EAX (R1): EAX bits 8..31 are the vf86 result; a virtual callee may return without writing EAX, and EAX at that call is the sysif vtable pointer (`mov eax,[ecx]`), so
// the call goes through a naked preload thunk (Call86) that enters it with that EAX. 0x00404450's EAX is not needed beyond AL, and it writes EAX itself before any return
// (`mov eax,[esi]` is its 4th instruction). vf86 pop count: frame evidence `and al,bl ; pop ebx ; ret` right after the call: the saved EBX is popped from [esp], so the callee pops 0.
// Size 26 (0x00405B10..0x00405B29; capstone over the exe bytes, NOP filler follows the RET).
// Verified in the function lab (tests/lab/FUN_00405b10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x158]   (ECX = the sysif object, EAX = its vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_00405b10_Call86(void* /*sys*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x158]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00405b10(void* self, void* /*edx*/) {
    const uint32_t b = h2::callThis<uint32_t>(0x00404450, self);
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t r = FUN_00405b10_Call86(sys);
    return (r & 0xFFFFFF00u) | (r & b & 0xFFu);
}

} // namespace h2::impl
