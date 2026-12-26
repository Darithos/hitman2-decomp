// FUN_005c1ed0 -- 0x005C1ED0 -- vec3 scale: dst = src * s (three floats), a TRUE REGISTER convention: ECX = dst, EDX = src, one float on the stack.
//
//   void __fastcall FUN_005c1ed0(float* dst /*ECX*/, const float* src /*EDX*/, float s);     // RET 4; callers (CollideLineBetweenParticles3, FUN_004D9C60, ZeroOut ... 188 sites): `lea edx,[src] ; mov ecx,dst ; push s ; call`
//
//   dst[0] = s * src[0] ; dst[1] = s * src[1] ; dst[2] = s * src[2]        // each product: FLD s ; FMUL m32 ; FSTP m32 (the live x87 precision, SNaN quieting and rounding come from the same instructions)
//
// EAX: never written (the original returns the caller's EAX). ECX and EDX are both inputs, so `entryEax` is impossible: `void`. Of the 188 call sites the DFS in the lab notes found none that reads EAX
// before writing it (7 sites return right after the call: the enclosing function's own EAX contract, not checked further).
// Verified in the function lab (tests/lab/FUN_005c1ed0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall FUN_005c1ed0(void* dst, const void* src, float s) {
    __asm {
        mov  ecx, dst
        mov  edx, src
        fld  s
        fmul dword ptr [edx]
        fstp dword ptr [ecx]
        fld  s
        fmul dword ptr [edx + 4]
        fstp dword ptr [ecx + 4]
        fld  s
        fmul dword ptr [edx + 8]
        fstp dword ptr [ecx + 8]
    }
}

} // namespace h2::impl
