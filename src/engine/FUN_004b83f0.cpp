// FUN_004b83f0 -- 0x004B83F0 -- TextureAnim helper (called from 0x004B8410 and 0x004B8473): read one float from the stream a1 and store it at this+0x72.
//
//   uint32_t __thiscall FUN_004b83f0(void* this, void* stream);   // RET 4; EAX = whatever 0x005C1240 leaves in EAX
//
//   ST0 = 0x005C1240(stream);                  // `mov ecx,[esp+8] ; call 0x005C1240`: register call, ECX = the stream argument, no stack arguments, plain RET; "operator float":
//                                              // returns the value in ST0 and ADVANCES the stream's cursor
//   *(float*)(this + 0x72) = (float)ST0;       // `fstp dword ptr [esi+0x72]` (FSTP m32: rounds to float, pops ST0)
//
// EAX AT THE RET: the EAX 0x005C1240 returns, untouched by the FSTP. 0x005C1240 writes ALL of EAX on every path (`xor eax,eax` at its first instruction after the prologue, nothing
// restores it), so the caller's entry EAX never reaches the RET and no preload is needed; the original's EAX is the callee's, hence the function returns uint32_t and the call and the
// FSTP are one naked helper (a C++ call cannot return both ST0 and EAX).
// Convention: ECX = this (kept in ESI, which the callee preserves), one stack argument, RET 4 (callers: `push <stream> ; mov ecx,<obj> ; call`).
// Verified in the function lab (tests/lab/FUN_004b83f0.cpp), full EAX, the x87 stack compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,stream ; call edx (ST0 = float result, EAX = its EAX) ; mov ecx,this ; fstp dword ptr [ecx+0x72] ; ret   (EAX is not touched after the call)
__declspec(naked) uint32_t __stdcall F83F0_CallStore(uintptr_t /*fn*/, uint32_t /*stream*/, void* /*self*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        call edx
        mov  ecx, [esp + 12]
        fstp dword ptr [ecx + 072h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004b83f0(void* self, void* /*edx*/, uint32_t stream) {
    return F83F0_CallStore(h2::resolveCall(0x005C1240), stream, self);
}

} // namespace h2::impl
