// FUN_005f1510 -- 0x005F1510 -- vtable method (slot 43 of the class with vtable 0x00661B58, data ref 0x00661C04): release the pointer stored at this+0xA274 and clear it.
//
//   uint32_t __thiscall FUN_005f1510(void* this);      // plain RET, no stack argument (no direct caller: vtable slot only)
//
//   p = [this+0xA274];
//   r = p;                                             // EAX after `mov eax,[esi+0xA274] ; test eax,eax ; jz` is p itself (= 0 on the skipped path)
//   if (p) r = 0x006294B0(p);                          // __cdecl, one stack argument (`push eax ; call ; add esp,4`), plain RET, reads no ECX; its result is the function's EAX
//   [this+0xA274] = 0;
//   return r;
//
// Callee-EAX (R1): 0x006294B0 (363 bytes, an API wrapper with many exits) is the LAST call, so its EAX is ours; it was not proven to write all of EAX on every path, and EAX at the call is p
// (`push eax` does not change it): the call goes through a naked thunk that enters it with EAX = p, the lab mock is a pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/FUN_005f1510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005f1510_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_005f1510_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_005f1510_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,p ; push eax ; call 0x006294B0 ; add esp,4      (cdecl, EAX = p at the call)
__declspec(naked) uint32_t __stdcall FUN_005f1510_Call(uint32_t /*p*/) {
    __asm {
        push 006294B0h
        call FUN_005f1510_ResEdx
        mov  eax, dword ptr [esp + 4]
        push eax
        call edx
        add  esp, 4
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f1510(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0xA274);
    uint32_t r = p;
    if (p != 0u) r = FUN_005f1510_Call(p);
    h2::wr<uint32_t>(self, 0xA274, 0u);
    return r;
}

} // namespace h2::impl
