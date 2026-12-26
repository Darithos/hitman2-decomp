// ZHitmanActionSlash_HitLocation -- 0x00524010 -- compute the slash's hit segment into a 0x18-byte local buffer (0x00524050) and test it against enemies with 0x00527F00 (CheckEnemyImpact).
//
//   uint32_t __thiscall ZHitmanActionSlash_HitLocation(void* this, uint32_t unused);   // RET 4: the stack argument is NEVER read; EAX = the result of 0x00527F00 (see Callee-EAX)
//
//   uint8_t buf[0x18];                                                  // `sub esp,0x18`: both pointers below point INTO this frame
//   0x00524050(this /*ECX*/, buf + 0xC, buf);                           // __thiscall, RET 8 (2 stack arguments: arg1 = buf+0xC, arg2 = buf); it may write the whole 0x18 bytes; result dead
//   return 0x00527F00(this /*ECX*/, buf + 0xC, buf, 0x42200000 /*40.0f*/, 0x005242B0 /*callback*/, [this+0xC]);    // __thiscall, RET 0x14 (5 stack arguments); [this+0xC] read AFTER the first call
//
// Callee-EAX: 0x00527F00 ends in `mov al,[esp+0x13]` / `mov al,1` (it writes only AL; bits 8..31 are whatever its own code left), so the original's EAX at the call matters: it is `lea eax,[esp+0x10]`
// = the buffer address `buf` (the second argument). The call goes through a naked thunk that enters the callee with ECX = this and EAX = buf and returns its EAX unchanged.
// R2: the callee may use the whole 0x18-byte area: `buf` is 0x18 bytes (audit_locals: one slot of 0x18).
// Caller: CallBack (0x00523E9C), one pushed argument that this function ignores.
// Verified in the function lab (tests/lab/ZHitmanActionSlash_HitLocation.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl HitLocation_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall HitLocation_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call HitLocation_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// 0x00527F00 as __thiscall(a1..a5) with EAX preloaded (the callee returns only AL's worth)
__declspec(naked) uint32_t __stdcall HitLocation_Call527F00(void* /*self*/, uint32_t /*eaxIn*/, void* /*a1*/, void* /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/) {
    __asm {
        push 0x00527F00
        call HitLocation_ResEdx
        push dword ptr [esp + 1Ch]          // a5
        push dword ptr [esp + 1Ch]          // a4
        push dword ptr [esp + 1Ch]          // a3
        push dword ptr [esp + 1Ch]          // a2
        push dword ptr [esp + 1Ch]          // a1
        mov  ecx, [esp + 18h]
        mov  eax, [esp + 1Ch]
        call edx
        ret  1Ch
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionSlash_HitLocation(void* self, void* /*edx*/, uint32_t /*unused*/) {
    uint8_t buf[0x18];
    h2::callThis<uint32_t>(0x00524050, self, buf + 0xC, buf);
    const uint32_t cb = h2::rd<uint32_t>(self, 0x0C);
    return HitLocation_Call527F00(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)), buf + 0xC, buf, 0x42200000u, 0x005242B0u, cb);
}

} // namespace h2::impl
