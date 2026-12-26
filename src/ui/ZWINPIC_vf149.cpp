// ZWINPIC vtable slot 149 -- 0x004C4F30 -- scalar deleting destructor: run the destructor body (0x004C4F60) and, when bit 0 of the flags argument is set, call the global
// handler [0x006A8C88] (where a plain compiler would call operator delete; in this build the "delete" is the g_pInt3Handler call). Returns `this`.
//
//   uint32_t __thiscall ZWINPIC_vf149(ZWINPIC* this, uint32_t flags);        // RET 4; EAX = this on every path
//
// thiscall 0x004C4F60(this);                           // destructor body: __thiscall, no stack argument, plain RET (ECX = this; the original keeps `this` in ESI)
// if (flags & 1) {                                     // test byte ptr [esp+8],1: only the low bit of the low byte
//     h = [0x006A8C88];                                // g_pInt3Handler (global read once, after the destructor call)
//     if (h) h();                                      // `call eax`, EAX = h at the call, result ignored
//     else   INT3;                                     // the original continues after the INT3
// }
// return this;                                         // mov eax,esi on every path (also after the INT3 and after the handler call)
// EAX AT THE RET: the full `this` (`mov eax,esi`, a full write), never the callee's / handler's EAX; so no callee-EAX preload matters for the result. The handler call still goes
// through a naked helper with EAX = h like the original (and the INT3 is executed by the helper). The call is the "computed call" (`call eax`) that kept this function off the
// earlier waves: the target is a plain function pointer read from a global with no arguments; ECX/EDX at the call are junk in the original (the destructor body's leftovers)
// and junk here (the real handler is not known statically; it is the same global callback AllocEntity and ZParticleController_vf131 call).
// Unchecked by the lab: the real destructor body 0x004C4F60 (mocked: it is SEH-framed and calls other game code) and the real handler's register clobbering beyond the cdecl set.
// Verified in the function lab (tests/lab/ZWINPIC_vf149.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall ZWINPIC_vf149_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZWINPIC_vf149(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004C4F60, self);
    if (flags & 1u) {
        ZWINPIC_vf149_Int3Handler(h2::g<uint32_t>(0x006A8C88));
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
