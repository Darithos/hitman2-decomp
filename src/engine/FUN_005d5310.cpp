// FUN_005d5310 -- 0x005D5310 -- scriptdll.cpp: reads the system interface through the .rdata pointer 0x006643D8 (it holds 0x006A8C64 = &g_pSysInterface); when the byte [[sys+0x98]+0xBAE] is 0 it calls
// virtual slot 5 (vtable offset 0x14, one stack argument = a) on the objects [obj+0xA0] and [obj+0xA4] (obj = [this+0xC], each only when non-null); then [obj+0x9C] is incremented and RegisterZMsg
// 0x004206E0 is called through the .rdata function pointer 0x00664424 (__thiscall on [sys+0x98], four stack arguments 0x687EE0, 0, 0x69C174, 0x172, RET 0x10); AX is stored into the global word 0x006C69B0.
//
//   uint32_t __thiscall FUN_005d5310(void* this, uint32_t a);   // RET 4; EAX = RegisterZMsg's result in full
//
// Slot 5: the receivers' class is unknown; the slot must pop 4 (the original's own `pop edi ; ret 4` only balances then). Callee-EAX rule: RegisterZMsg ends in a partial-AX write on some paths, so it
// is called through the naked preload thunk CallEax below with the original's EAX at the call (= the value read from 0x006643D8 = 0x006A8C64) and its result is returned as is. The .rdata dword
// 0x00664424 is read at the call (it is a constant; the lab patches it). The original reads [this+0xC] afresh before every use: so does this version.
// Verified in the function lab (tests/lab/FUN_005d5310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(fn, ecx, a, b, c, d, eax): enters `fn` (a __thiscall RET 0x10) with ECX = ecx, EAX = eax and the four stack arguments a, b, c, d (a pushed last).
__declspec(naked) uint32_t __stdcall FUN_005d5310_CallEax(uint32_t /*fn*/, uint32_t /*ecx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*eax*/) {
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

uint32_t __fastcall FUN_005d5310(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t sysAddr = h2::g<uint32_t>(0x006643D8);                  // mov eax,[0x006643d8]
    void* const engine = h2::rdp(h2::gp(sysAddr), 0x98);                    // mov ecx,[eax] ; mov edx,[ecx+0x98]
    if (h2::rd<uint8_t>(engine, 0xBAE) == 0) {
        void* p = h2::rdp(h2::rdp(self, 0xC), 0xA0);
        if (p) h2::vcall<uint32_t>(p, 5, a);                                // vtable offset 0x14
        p = h2::rdp(h2::rdp(self, 0xC), 0xA4);
        if (p) h2::vcall<uint32_t>(p, 5, a);
    }
    void* const obj = h2::rdp(self, 0xC);
    h2::wr<uint32_t>(obj, 0x9C, h2::rd<uint32_t>(obj, 0x9C) + 1u);          // inc edi ; mov [esi+0x9c],edi
    const uint32_t sysAddr2 = h2::g<uint32_t>(0x006643D8);                  // mov eax,[0x006643d8] (EAX at the call below)
    void* const engine2 = h2::rdp(h2::gp(sysAddr2), 0x98);
    const uint32_t r = FUN_005d5310_CallEax(h2::g<uint32_t>(0x00664424), (uint32_t)(uintptr_t)engine2, 0x00687EE0u, 0u, 0x0069C174u, 0x172u, sysAddr2);
    h2::gset<uint16_t>(0x006C69B0, (uint16_t)r);                            // mov [0x006c69b0],ax
    return r;
}

} // namespace h2::impl
