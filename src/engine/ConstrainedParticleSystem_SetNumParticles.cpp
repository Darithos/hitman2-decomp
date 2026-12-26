// ConstrainedParticleSystem::SetNumParticles -- 0x004E0360 (computed call: `call eax` through the global function pointer g_pInt3Handler, 0x006A8C88)
//
//   void __thiscall SetNumParticles(ConstrainedParticleSystem* this, int n, bool grow);    // RET 8
//
// Original:
//     old = [this+0x28];  if (n > old && grow) { h = [0x006A8C88]; if (h) h(); else INT3; }   // signed compare (JLE)
//     [this+0x28] = n;                                                       // the field is the NumParticles capacity: it is only ever GROWN through the handler check
//
// EAX at the RET (R1, the function is not void for its callers):
//     n <= old:              EAX = old
//     n > old, flag byte 0:  EAX = old & 0xFFFFFF00   (`mov al,[esp+0x10]` wrote AL = 0; bits 8..31 stay the old value's)
//     handler set:         EAX = whatever the handler leaves in EAX. The original calls it with EAX = the handler pointer (`mov eax,[g]; ... call eax`) and ECX = this, so a handler that
//                          returns without writing EAX hands the pointer back: the call goes through a naked thunk that preloads EAX and ECX the same way (callee-EAX rule).
//     handler null:        INT3 (`__debugbreak`, the original continues after it when the exception is handled), then EAX = 0 (the null that was just tested).
//
// Unchecked assumptions (the lab cannot see them): the handler is assumed to be a `void(*)()` that reads neither a stack argument nor any register (the original enters it
// with ECX = this and EDX = whatever the caller had; the thunk passes ECX = this and leaves EDX alone); it is mocked in the lab. Globals: 0x006A8C88 read once, only on the grow path.
// The INT3 path is driven in the lab with a vectored handler that continues after the breakpoint (original and reimplementation both execute the INT3).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetNumParticles.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax, fn ; (ecx = this) ; call eax   -- the handler is entered with EAX = its own address, like the original
__declspec(naked) uint32_t __fastcall SetNumParticles_CallHandler(uint32_t fn, uint32_t thisv) {
    __asm {
        mov  eax, ecx
        mov  ecx, edx
        call eax
        ret
    }
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_SetNumParticles(void* self, void* /*edx*/, int32_t n, uint32_t flag) {
    const int32_t old = h2::rd<int32_t>(self, 0x28);
    if (n <= old || (flag & 0xFFu) == 0u) {                 // `mov al,[esp+0x10]; test al,al`: only the low byte of the 2nd argument counts
        h2::wr<int32_t>(self, 0x28, n);
        if (n <= old) return static_cast<uint32_t>(old);    // EAX = the old value
        return static_cast<uint32_t>(old) & 0xFFFFFF00u;    // flag path: AL was loaded with the (zero) flag byte, EAX bits 8..31 stay the old value's
    }
    const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
    uint32_t eax;
    if (fn != 0u) {
        eax = SetNumParticles_CallHandler(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    } else {
        __debugbreak();                                     // INT3, execution continues after it
        eax = 0u;
    }
    h2::wr<int32_t>(self, 0x28, n);
    return eax;
}

} // namespace h2::impl
