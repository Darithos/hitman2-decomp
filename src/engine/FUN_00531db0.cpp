// FUN_00531db0 -- 0x00531DB0 -- (sysmemnew.h) read a count from the object at [g_pSysInterface + 0x1704] (+0x1218), keep it at this+0x240, ask 0x004DFA10 (an allocation-style helper) for
// 2*count units and record the result at this+0x238 and result+count at this+0x23C. Returns the helper's result.
// Caller: FUN_00531D00 0x00531D40 (`mov ecx,esi ; call`, the result is not used there).
//
//   uint32_t __thiscall FUN_00531db0(void* this);        // plain RET, no stack argument; ECX = this (`mov esi,ecx`); EAX = the result of 0x004DFA10 in the original's EAX (see below)
//
//   cnt = [[g_pSysInterface] + 0x1704] + 0x1218 (dword);   // g_pSysInterface (0x006A8C64) read once, unchecked; the object pointer at +0x1704 read unchecked
//   this->0x240 = cnt;
//   r = 0x004DFA10(cnt * 2);                               // __cdecl (`push edx ; call ; ... add esp,4`), one argument, plain RET
//   this->0x238 = r;  this->0x23C = this->0x240 (RE-READ after the call) + r;
//   return r;
//
// Callee-EAX: 0x004DFA10 does not write EAX on every path (it tail-calls / virtual-calls with EAX = the vtable pointer or the masked argument, and a callee of those may return without
// writing it): the call goes through a naked preload thunk that enters it with the original's EAX at the call (= cnt, the dword just loaded: `mov eax,[ecx+0x1218]` ... `push edx ; call`).
// The target address goes through h2::resolveCall (ResEdx: EDX = target, EAX/ECX preserved) so the lab can stand a mock in.
// Verified in the function lab (tests/lab/FUN_00531db0.cpp): 0x004DFA10 is mocked by a naked EAX pass-through (cdecl). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_00531db0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_00531db0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_00531db0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// eax = eaxIn ; push arg ; call 0x004DFA10 ; add esp,4      (__cdecl callee, one stack argument)
__declspec(naked) uint32_t __stdcall FUN_00531db0_CallDFA10(uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, [esp + 8]
        push dword ptr [esp + 4]
        push 0x004DFA10
        call FUN_00531db0_ResEdx
        call edx
        add  esp, 4
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00531db0(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    const uint32_t cnt = h2::rd<uint32_t>(obj, 0x1218);
    h2::wr<uint32_t>(self, 0x240, cnt);
    const uint32_t r = FUN_00531db0_CallDFA10(cnt + cnt, cnt);
    const uint32_t sum = h2::rd<uint32_t>(self, 0x240) + r;
    h2::wr<uint32_t>(self, 0x238, r);
    h2::wr<uint32_t>(self, 0x23C, sum);
    return r;
}

} // namespace h2::impl
