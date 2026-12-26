// CElevatorPanel_End -- 0x004D31F0 -- CElevatorPanel::End (slot 27 of the vtable 0x00652F20 that CElevatorPanel's constructor 0x004D2FA0 stores into [this]; no direct caller): when the
// dword at this+0x76 is not zero, call 0x004D3200 (the panel's work routine) with it as the argument.
//
//   uint32_t __thiscall CElevatorPanel_End(void* this);     // plain RET, no stack argument; EAX = 0 when [this+0x76] == 0, else the EAX 0x004D3200 leaves
//
//   p = [this+0x76];  if (p) 0x004D3200(this, p);          // __thiscall, one stack argument (RET 4), ECX = this still (ECX is not written before the call)
//   return p ? <EAX left by 0x004D3200> : 0;
//
// Callee-EAX: 0x004D3200 returns after paths that end in a call result or in `jz 0x004D3406` exits, so its EAX is not provably written on every path; the original's EAX at the call is p
// (`mov eax,[ecx+0x76]` ; `push eax`). The call therefore goes through a naked thunk that loads ECX and EAX like the original (F31F0_Call) and the lab mock is a naked pass-through that
// sometimes returns its entry EAX. The PS2 twin is an empty function (8 bytes): PC differs, the PC asm is the truth.
// Verified in the function lab (tests/lab/CElevatorPanel_End.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,p ; push p ; call fn ; ret 12      -- __thiscall original with one stack argument (RET 4), entered with EAX = p (EDX is clobbered: the callee writes it before reading)
__declspec(naked) uint32_t __stdcall F31F0_Call(uintptr_t /*fn*/, void* /*self*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        mov  edx, [esp + 8]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CElevatorPanel_End(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x76);
    if (p == 0u) return 0u;
    return F31F0_Call(h2::resolveCall(0x004D3200), self, p);
}

} // namespace h2::impl
