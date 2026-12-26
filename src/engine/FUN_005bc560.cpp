// FUN_005bc560 -- 0x005BC560 -- (zbasegeom.cpp) set the node's transform: a2 = 3 dwords (position, stored at this+0x24..0x2C), a1 = the 9-dword matrix block stored at this+0x00..0x23. When
// BOTH already equal the stored values nothing happens (the compare is `repe cmpsd`: 3 dwords of a2 against this+0x24, then 6 dwords of a1 against this+0; the second compare only runs when
// the first one matched). Otherwise: copy a2 to this+0x24..0x2C, set bit 0x100000 in [this+0x3C], call 0x005C2080 (a 9-dword copy of a1 over this, ECX = this, EDX = a1, plain RET: a register
// convention), set the bit again (re-read), and notify through the engine: ecx = [[[0x006643D8]]+0x98] (0x006643D8 holds 0x006A8C64, the ADDRESS of g_pSysInterface; the value is an .rdata
// constant, read with h2::g), then ecx = [ecx+0x5D1B] (unaligned), `push this ; call [[ecx]+0]` (slot 0, one stack argument, receiver unknown slot 0).
//
//   uint32_t __thiscall FUN_005bc560(void* this, const uint32_t* mat9, const uint32_t* pos3);    // RET 8 (a1 = mat9, a2 = pos3)
//   EAX: equal path = this+0x24 (the `lea eax,[ebx+0x24]` at the top); update path = the result of the slot-0 call in full (the original's EAX at that call = [g_pSysInterface], so the call goes
//   through a naked preload thunk and the lab mock is a naked pass-through).
//
// Global: g_pSysInterface 0x006A8C64 (pointer, read through the .rdata indirection 0x006643D8, unchecked).
// Verified in the function lab (tests/lab/FUN_005bc560.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005bc560_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// ECX = this, EDX = a2: tail-jumps to the (lab-resolvable) 0x005C2080 (plain RET, reads ECX and EDX)
__declspec(naked) void __fastcall FUN_005bc560_Call2080(void* /*ecx*/, const void* /*edx*/) {
    __asm {
        push edx
        push ecx
        push 0x005C2080
        call FUN_005bc560_Resolve
        add  esp, 4
        pop  ecx
        pop  edx
        jmp  eax
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push arg ; call [edx]
__declspec(naked) uint32_t __stdcall FUN_005bc560_CallSlot0(void* /*obj*/, uint32_t /*eaxIn*/, void* /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005bc560(void* self, void* /*edx*/, const uint32_t* mat, const uint32_t* pos3) {
    uint8_t* const posDst = static_cast<uint8_t*>(self) + 0x24;
    bool same = true;
    for (int i = 0; i < 3 && same; ++i) same = pos3[i] == h2::rd<uint32_t>(self, 0x24u + 4u * i);
    if (same) {
        for (int i = 0; i < 6 && same; ++i) same = mat[i] == h2::rd<uint32_t>(self, 4u * i);
    }
    if (same) return (uint32_t)(uintptr_t)posDst;
    h2::wr<uint32_t>(self, 0x24, pos3[0]);
    h2::wr<uint32_t>(self, 0x28, pos3[1]);
    h2::wr<uint32_t>(self, 0x2C, pos3[2]);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x100000u);
    FUN_005bc560_Call2080(self, mat);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x100000u);
    const uint32_t sysAddr = h2::g<uint32_t>(0x006643D8);               // .rdata constant = 0x006A8C64, the address of g_pSysInterface
    void* const sys = h2::gp(sysAddr);                                  // mov eax,[edx] : the pointer stored in g_pSysInterface (EAX at the slot-0 call)
    void* const eng = h2::rdp(sys, 0x98);
    void* const obj = h2::rdp(eng, 0x5D1B);
    return FUN_005bc560_CallSlot0(obj, (uint32_t)(uintptr_t)sys, self);
}

} // namespace h2::impl
