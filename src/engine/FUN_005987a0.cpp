// FUN_005987a0 -- 0x005987A0 -- movealongpath.cpp: save nine consecutive dwords (this+0 ... this+0x20) to a stream, one `stream->Write32(value)` (0x0042BDC0) each.
//
//   uint32_t __thiscall FUN_005987a0(void* this, void* stream);     // RET 4; EAX = (result of the last 0x0042BDC0 call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   for (k = 0; k < 9; ++k) 0x0042BDC0(stream, [this + 4*k]);      // __thiscall (ECX = stream), 1 stack argument (the VALUE), RET 4
//   return 1 in AL
//
// Callee 0x0042BDC0 = `mov esi,ecx; ... call [vtable+0x10](&value, 4) ; mov eax,esi ; ret 4`: it writes all of EAX on its only path (read from asm), but the callee-EAX rule is applied: the
// EAX at the 7th call's entry is `mov eax,[esi+0x18]` (its own argument), the 8th is entered with the 7th's result and the 9th with the 8th's; calls 7..9 go through the naked preload thunk
// (CallEax1) and the test's mock is a naked pass-through. The first six calls' results never reach EAX (EAX is reloaded before the 4th and 7th). Verified in the function lab
// (tests/lab/FUN_005987a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_005987a0_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005987a0(void* self, void* /*edx*/, void* stream) {
    const uint32_t st = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    for (uint32_t k = 0; k < 6; ++k) h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 4u * k));
    const uint32_t v6 = h2::rd<uint32_t>(self, 0x18);
    const uint32_t r7 = FUN_005987a0_CallEax1(h2::resolveCall(0x0042BDC0), st, v6, v6);
    const uint32_t r8 = FUN_005987a0_CallEax1(h2::resolveCall(0x0042BDC0), st, r7, h2::rd<uint32_t>(self, 0x1C));
    const uint32_t r9 = FUN_005987a0_CallEax1(h2::resolveCall(0x0042BDC0), st, r8, h2::rd<uint32_t>(self, 0x20));
    return (r9 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
