// FUN_004cf740 -- 0x004CF740 -- doors.cpp: if the check 0x004CF2F0(arg) passes, call this.vf10() (call [vt+0x28]) and then vf18 (call [vt+0x48]) on its result, and run 0x004CF0D0 when the state
// dword at this+0x53 is 0, 2 or 4.
//
//   uint32_t __thiscall FUN_004cf740(void* this, uint32_t arg);   // RET 4
//   EAX: r0 = 0x004CF2F0(arg) [RET 4, AL = 0/1, bits 8..31 from its inner call]; if (r0 & 0xFF) == 0 -> return r0 (EAX untouched after the call);
//        else obj = this.vf10(); obj.vf18(); v = [this+0x53]; if v in {0,2,4} -> r = 0x004CF0D0(this) ; return (r & 0xFFFFFF00) | 1 ; else return (v - 4) & 0xFFFFFF00 (`sub eax,2 ; ... ; xor al,al`)
//
// Callee-EAX: EAX at the 0x004CF2F0 call = arg (`mov eax,[esp+4]`, kept), at the vf10 call = r0, at the vf18 call = obj (`mov edx,[eax]; mov ecx,eax`), at the 0x004CF0D0 call = 0 (the
// `sub eax,..; jz` that reached it): each call goes through a naked preload thunk (direct ones resolved with ResEdx so the lab can mock them; ECX = this at the 0x004CF2F0 call: it hands
// ECX on). Slot numbers 10 and 18 are the byte offsets 0x28 / 0x48 / 4 read from the asm of this function; the receiver is `this` (the constructor-stored vtable was not looked up: the slots
// are used only through the preload thunks).
// Verified in the function lab (tests/lab/FUN_004cf740.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F740_Resolve(uintptr_t a) { return h2::resolveCall(a); }
__declspec(naked) void __stdcall F740_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F740_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,[esp+4] ; push eax ; call 0x004CF2F0  (ECX = this, EAX = arg at the call)
__declspec(naked) uint32_t __stdcall F740_Check(void* /*self*/, uint32_t /*arg*/) {
    __asm {
        push 0x004CF2F0
        call F740_ResEdx
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push eax
        call edx
        ret  8
    }
}
// mov edx,[esi] ; mov ecx,esi ; call [edx+0x28]   (EAX = r0)
__declspec(naked) uint32_t __stdcall F740_Vf10(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x28]
        ret  8
    }
}
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x48]   (EAX = obj)
__declspec(naked) uint32_t __stdcall F740_Vf18(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        call dword ptr [edx + 0x48]
        ret  4
    }
}
// mov ecx,esi ; call 0x004CF0D0   (EAX = 0)
__declspec(naked) uint32_t __stdcall F740_Run(void* /*self*/) {
    __asm {
        push 0x004CF0D0
        call F740_ResEdx
        mov  ecx, [esp + 4]
        xor  eax, eax
        call edx
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004cf740(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t r0 = F740_Check(self, arg);
    if ((r0 & 0xFFu) == 0u) return r0;
    void* const obj = reinterpret_cast<void*>(F740_Vf10(self, r0));
    F740_Vf18(obj);
    const uint32_t v = h2::rd<uint32_t>(self, 0x53);
    if (v == 0u || v == 2u || v == 4u) {
        const uint32_t r = F740_Run(self);
        return (r & 0xFFFFFF00u) | 1u;
    }
    return (v - 4u) & 0xFFFFFF00u;
}

} // namespace h2::impl
