// FUN_00598820 -- 0x00598820 -- movealongpath.cpp: load nine consecutive dwords (this+0, +4 ... +0x20) from a stream, one `stream->Read32(ptr)` (0x0042BDE0) each.
//
//   uint32_t __thiscall FUN_00598820(void* this, void* stream);     // RET 4; EAX = (result of the last 0x0042BDE0 call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   for (k = 0; k < 9; ++k) 0x0042BDE0(stream, this + 4*k);     // __thiscall (ECX = stream), 1 stack argument (the destination pointer), RET 4
//   return 1 in AL                                               // the upper EAX bits are the last call's EAX
//
// Calls: 0x0042BDE0 = `mov esi,ecx; ... call [vtable+0x18](ptr, 4) ; mov eax,esi ; ret 4` (read it from asm: it writes ALL of EAX on its only path, EAX = ECX = the stream), but the
// callee-EAX rule is applied anyway: the EAX at the entry of the 8th call is `lea eax,[esi+0x1c]` (= its own argument) and the 9th call is entered with the 8th call's result, so those two go
// through a naked preload thunk (CallEax1) and the test's mock is a naked pass-through that sometimes returns its entry EAX. The first seven results never reach EAX (each is overwritten by a
// `lea eax`). Verified in the function lab (tests/lab/FUN_00598820.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_00598820_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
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

uint32_t __fastcall FUN_00598820(void* self, void* /*edx*/, void* stream) {
    const uint32_t s = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t st = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    for (uint32_t k = 0; k < 7; ++k) h2::callThis<uint32_t>(0x0042BDE0, stream, s + 4u * k);
    const uint32_t r8 = FUN_00598820_CallEax1(h2::resolveCall(0x0042BDE0), st, s + 0x1Cu, s + 0x1Cu);
    const uint32_t r9 = FUN_00598820_CallEax1(h2::resolveCall(0x0042BDE0), st, r8, s + 0x20u);
    return (r9 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
