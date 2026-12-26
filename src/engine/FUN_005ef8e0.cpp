// FUN_005ef8e0 -- 0x005EF8E0 -- sound object: when the sub-object at this+0x4AB4 accepts a1 (vf10), tell the sub-object at this+0x4A08 (vf1) and the first one again (vf15), then mark the record
// the engine returns for a1 (sound.cpp).
//
//   uint32_t __thiscall FUN_005ef8e0(void* this, uint32_t a1);   // RET 4; EAX = 0, or the record pointer returned by 0x004242C0 (also 0 when it returns 0)
//
//   sub = this + 0x4AB4;
//   if (sub.vf10(a1) == 0) return 0;                    // call [vtbl+0x28], one stack argument, ECX = sub; the WHOLE EAX is tested (`test eax,eax`)
//   (this + 0x4A08).vf1(a1);                            // call [vtbl+4] of the object at this+0x4A08, one stack argument
//   sub.vf15(a1);                                       // call [vtbl+0x3C], one stack argument
//   e = [[0x006A8C64]+0x98];                            // g_pSysInterface (reached through the rdata cell 0x006643D8) -> engine object; passed as ECX but 0x004242C0 ignores ECX
//   p = [0x00664450](a1);                               // the rdata cell 0x00664450 holds the constant 0x004242C0: __stdcall (RET 4), reads the global g_pSysInterface itself, returns EAX = a record or 0
//   if (p) [p+4] = 3;  return p;
//
// vf10 (vtbl+0x28): the result reaches the test of the whole EAX, so the call goes through a naked thunk entering the callee with EAX = the vtable pointer ([sub], as `mov eax,[ebx+0x4AB4]`).
// 0x004242C0 is called directly through h2::callStd (a constant pointer in rdata in the original; the lab patches that cell to the same mock). Global read: 0x006A8C64 (pointer fixture in
// the lab test). The vtable slot numbers are not related to a stored vtable (members are other classes). Verified in the function lab (tests/lab/FUN_005ef8e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// stdcall(sub, a1): ecx = sub ; eax = [sub] ; push a1 ; call [eax+0x28] ; ret 8
__declspec(naked) uint32_t __stdcall F5ef8e0_Call10(void* /*sub*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x28]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005ef8e0(void* self, void* /*edx*/, uint32_t a1) {
    uint8_t* const sub = static_cast<uint8_t*>(self) + 0x4AB4;
    if (F5ef8e0_Call10(sub, a1) == 0u) return 0u;
    h2::vcall<void>(static_cast<uint8_t*>(self) + 0x4A08, 1, a1);
    h2::vcall<void>(sub, 15, a1);
    void* const sys = h2::gp(0x006A8C64);
    volatile uint32_t engine = h2::rd<uint32_t>(sys, 0x98);      // loaded into ECX for the call; 0x004242C0 ignores it
    (void)engine;
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callStd<uint32_t>(0x004242C0, a1)));
    if (p == nullptr) return 0u;
    h2::wr<uint32_t>(p, 4, 3u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
