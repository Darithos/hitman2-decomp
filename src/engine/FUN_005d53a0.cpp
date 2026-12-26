// FUN_005d53a0 -- 0x005D53A0 -- scriptdll.cpp: counterpart of FUN_005d5310: decrements [obj+0x9C] (obj = [this+0xC]) and, at 0, calls 0x005DC4F0 on [obj+4] (thiscall, no stack argument, RET 0); then, when
// the byte [[sys+0x98]+0xBAE] is 0 (sys through the .rdata pointer 0x006643D8 = &g_pSysInterface), virtual slot 6 (vtable offset 0x18, no stack argument) on [obj+0xA0] / [obj+0xA4] when non-null;
// finally RegisterZMsg 0x004206E0 through the .rdata function pointer 0x00664424 (__thiscall on [sys+0x98], four stack arguments 0x687EE0, 0, 0x69C174, 0x183, RET 0x10) and AX -> the global word 0x006C69B0.
//
//   uint32_t __thiscall FUN_005d53a0(void* this);   // plain RET; EAX = RegisterZMsg's result in full
//
// Slot 6: receivers of unknown class, no stack argument (no push before the call). Callee-EAX rule: RegisterZMsg may write only AX, so it is called through the naked preload thunk CallEax below with the
// original's EAX at the call (the value read from 0x006643D8 = 0x006A8C64). 0x005DC4F0 (RET 0, ECX = [obj+4]) result is dead. [this+0xC] is re-read before every use, as in the original.
// Verified in the function lab (tests/lab/FUN_005d53a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(fn, ecx, a, b, c, d, eax): enters `fn` (a __thiscall RET 0x10) with ECX = ecx, EAX = eax and the four stack arguments a, b, c, d (a pushed last).
__declspec(naked) uint32_t __stdcall FUN_005d53a0_CallEax(uint32_t /*fn*/, uint32_t /*ecx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*eax*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, dword ptr [esp + 24]
        mov  eax, dword ptr [esp + 44]
        call dword ptr [esp + 20]
        ret  28
    }
}
} // namespace

uint32_t __fastcall FUN_005d53a0(void* self, void* /*edx*/) {
    void* obj = h2::rdp(self, 0xC);
    h2::wr<uint32_t>(obj, 0x9C, h2::rd<uint32_t>(obj, 0x9C) - 1u);          // dec dword ptr [eax+0x9c]
    obj = h2::rdp(self, 0xC);
    if (h2::rd<uint32_t>(obj, 0x9C) == 0u)                                  // re-read
        h2::callThis<uint32_t>(0x005DC4F0, h2::rdp(obj, 0x4));
    const uint32_t sysAddr = h2::g<uint32_t>(0x006643D8);
    void* const engine = h2::rdp(h2::gp(sysAddr), 0x98);
    if (h2::rd<uint8_t>(engine, 0xBAE) == 0) {
        void* p = h2::rdp(h2::rdp(self, 0xC), 0xA0);
        if (p) h2::vcall<uint32_t>(p, 6);                                   // vtable offset 0x18
        p = h2::rdp(h2::rdp(self, 0xC), 0xA4);
        if (p) h2::vcall<uint32_t>(p, 6);
    }
    const uint32_t sysAddr2 = h2::g<uint32_t>(0x006643D8);                  // EAX at the call below
    void* const engine2 = h2::rdp(h2::gp(sysAddr2), 0x98);
    const uint32_t r = FUN_005d53a0_CallEax(h2::g<uint32_t>(0x00664424), (uint32_t)(uintptr_t)engine2, 0x00687EE0u, 0u, 0x0069C174u, 0x183u, sysAddr2);
    h2::gset<uint16_t>(0x006C69B0, (uint16_t)r);
    return r;
}

} // namespace h2::impl
