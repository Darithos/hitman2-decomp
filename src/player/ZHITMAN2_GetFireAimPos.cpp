// ZHITMAN2_GetFireAimPos -- 0x0051CC40 -- ZHITMAN2::GetFireAimPos(float* out) (zhitman2.cpp; callers FUN_0051cbe0 and UseWeapon at 0x0051D934): write the default aim position (0, 120.0f, 0) to *out, then
// let 0x0051D9A0 (when the aimed-at object this[+0x108C] resolves to a target through 0x00596BB0) or 0x005205B0 (otherwise) compute the real one into the same buffer.
//
//   uint32_t __thiscall ZHITMAN2_GetFireAimPos(void* this, float* out);   // RET 4; EAX = the result of 0x0051D9A0 / 0x005205B0 in full
//
//   out[0] = 0;  out[1] = 120.0f (0x42F00000);  out[2] = 0;                // stored as dwords
//   if (this[+0x1090] != 0 && this[+0x1091] == 0) {                       // bytes
//       t = 0x00596BB0(this[+0x108C] /*ECX*/);                            // __thiscall, no stack argument: `mov eax,[ecx+0x10] ; ret`
//       if (t != 0) return 0x0051D9A0(this /*ECX*/, t, out);              // __thiscall, RET 8; EAX at the call = t
//   }
//   return 0x005205B0(this /*ECX*/, out);                                 // __thiscall, RET 4; writes EAX on both of its paths (`mov eax,[esp+0x10]` before the branch): the out pointer
//
// Callee-EAX (R1): 0x0051D9A0 ends in a virtual call / a call whose EAX it does not rewrite (the result of `call [eax+0x88]`, 0x005BD700 ...): a partial or untouched EAX path exists, so the call goes through
// a naked preload thunk (EAX = t at the call); the lab mock is a naked pass-through. 0x005205B0 writes EAX fully on every path (plain call); 0x00596BB0 writes it fully.
// Verified in the function lab (tests/lab/ZHITMAN2_GetFireAimPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl GetFireAimPos_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall GetFireAimPos_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call GetFireAimPos_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// push out ; push t(=EAX) ; mov ecx,this ; call 0x0051D9A0      (the callee pops 8 bytes)
__declspec(naked) uint32_t __stdcall GetFireAimPos_Call51D9A0(void* /*self*/, uint32_t /*t*/, void* /*out*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 0x0051D9A0
        call GetFireAimPos_ResEdx
        push dword ptr [esp + 12]
        push eax
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_GetFireAimPos(void* self, void* /*edx*/, void* out) {
    h2::wr<uint32_t>(out, 0, 0u);
    h2::wr<uint32_t>(out, 4, 0x42F00000u);
    h2::wr<uint32_t>(out, 8, 0u);
    if (h2::rd<uint8_t>(self, 0x1090) != 0 && h2::rd<uint8_t>(self, 0x1091) == 0) {
        const uint32_t t = h2::callThis<uint32_t>(0x00596BB0, h2::rdp(self, 0x108C));
        if (t != 0) return GetFireAimPos_Call51D9A0(self, t, out);
    }
    return h2::callThis<uint32_t>(0x005205B0, self, out);
}

} // namespace h2::impl
