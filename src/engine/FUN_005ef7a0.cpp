// FUN_005ef7a0 -- 0x005EF7A0 -- sound-engine object vtable slot 18 (vtables 0x00661420 / 0x00661810: 0x00661468 / 0x00661858; no direct caller): resolve the reference `a` through the engine
// object and hand the result to this->vf19.
//
//   uint32_t __thiscall FUN_005ef7a0(void* this, uint32_t a);        // RET 4; EAX = 0 when the lookup fails, else the result of vf19 (all of EAX: vf19 = 0x005EF7E0 returns only AL)
//
//   cell = [0x006643D8];  sys = [cell];  eng = [sys + 0x98];             // .rdata cell holding 0x006A8C64 (&g_pSysInterface); two loads, unchecked
//   r = [0x00664450](eng, a);                                            // `push eax(=a) ; call dword ptr [0x00664450]` : .rdata function pointer = 0x004242C0 (SRefToPtr), __thiscall,
//                                                                        //   one stack argument, RET 4; EAX = a at the call
//   if (r == 0) return 0;                                                // `test eax,eax ; jnz ; xor al,al` : EAX is already 0 there, so EAX = 0 exactly
//   return this->vf19(r);                                                // `mov edx,[esi]` (the vtable is read AFTER the first call) ; `push eax(=r) ; mov ecx,esi ; call [edx+0x4c]` ; RET 4
//
// Callee-EAX (stricter wave rule): the first call is through a pointer cell and the second one through `this`: both go through naked preload thunks with the EAX the original has there
// (a, then r); the lab mocks are naked pass-throughs that sometimes return their entry EAX. Slot 19 (0x005EF7E0, the same target in both vtables, RET 4) writes only AL on its `xor al,al /
// mov al,1` paths: the upper bits of EAX are then r's, which the preload reproduces. Constants 0x006643D8 / 0x00664450 are .rdata (read with g<>); g_pSysInterface is read once.
// Decided from the asm (ECX moved to ESI before use, RET 4); the only references are the two vtable slots.
// Verified in the function lab (tests/lab/FUN_005ef7a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; push arg ; call fn   (fn = a __thiscall original with one stack argument: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005ef7a0_Call1(uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005ef7a0(void* self, void* /*edx*/, uint32_t a) {
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const eng = h2::rdp(sys, 0x98);
    const uint32_t r = FUN_005ef7a0_Call1(P(eng), a, h2::g<uint32_t>(0x00664450), a);
    if (r == 0) return 0u;
    const void* const vt = h2::rdp(self, 0);
    return FUN_005ef7a0_Call1(P(self), r, h2::rd<uint32_t>(vt, 0x4C), r);
}

} // namespace h2::impl
