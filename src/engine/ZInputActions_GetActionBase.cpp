// ZInputActions_GetActionBase -- 0x00409060 -- look an action up in the action table at [this+0x1338] and remember its list base in [this+0x133C]; returns what the lookup returned.
//
//   uint32_t __thiscall ZInputActions_GetActionBase(void* this, uint32_t key);   // RET 4; EAX = r, the result of 0x005B44A0 (full EAX, see below)
//
//   r = 0x005B44A0([this+0x1338], key) ;           // __thiscall (ECX = [this+0x1338]), one stack argument, RET 4 (an SEH-protected 290-byte lookup)
//   if (r == 0) return 0 ;
//   t = [r] ;
//   if (t == 0 || t == 1) {                         // `test ecx,ecx ; jnz` / `cmp ecx,1`
//       b = [r+0xC] ;
//       [this+0x133C] = b ? b - 4 : 0 ;
//   }
//   return r ;
//
// EAX rule: the lookup is entered with EAX = key (`mov eax,[esp+4] ; push eax`) and may leave EAX untouched on some path; r is the EAX at every RET, so the call goes through a naked preload
// thunk (ECX, EAX = key, one stack argument) and the lab mock is a naked EAX pass-through. The `this` of the callee is the pointer stored at [this+0x1338], not this.
// Verified in the function lab (tests/lab/ZInputActions_GetActionBase.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl GAB_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall GAB_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call GAB_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,[this+0x1338] ; mov eax,key ; push eax ; call 0x005B44A0
__declspec(naked) uint32_t __stdcall GAB_Call5B44A0(void* /*ecx*/, uint32_t /*eaxIn*/, uint32_t /*key*/) {
    __asm {
        push 0x005B44A0
        call GAB_ResEdx
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZInputActions_GetActionBase(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t r = GAB_Call5B44A0(h2::rdp(self, 0x1338), key, key);
    if (r == 0u) return r;
    void* const p = (void*)(uintptr_t)r;
    const uint32_t t = h2::rd<uint32_t>(p, 0);
    if (t == 0u || t == 1u) {
        const uint32_t b = h2::rd<uint32_t>(p, 0xC);
        h2::wr<uint32_t>(self, 0x133C, b ? b - 4u : 0u);
    }
    return r;
}

} // namespace h2::impl
