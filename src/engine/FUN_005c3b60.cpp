// FUN_005c3b60 -- 0x005C3B60 -- vec2 subtract in place: this[0] -= src[0] ; this[1] -= src[1]. A TRUE REGISTER convention: ECX = destination {x,y}, EDX = source {x,y}.
//
//   void __fastcall FUN_005c3b60(float* dst /*ECX*/, const float* src /*EDX*/);        // plain RET, no stack argument (single caller: SetMousePos 0x004BDB79: `lea edx,[..] ; lea ecx,[..] ; call`)
//
//   FLD [ecx] ; FSUB [edx] ; FSTP [ecx] ; FLD [ecx+4] ; FSUB [edx+4] ; FSTP [ecx+4] ; ret            // x87 at the live precision, each result rounded by its store
//
// EAX: never written; ECX and EDX are both inputs so `entryEax` is impossible: `void` (the single caller does not read EAX).
// Verified in the function lab (tests/lab/FUN_005c3b60.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall FUN_005c3b60(void* dst, const void* src) {
    __asm {
        mov  ecx, dst
        mov  edx, src
        fld  dword ptr [ecx]
        fsub dword ptr [edx]
        fstp dword ptr [ecx]
        fld  dword ptr [ecx + 4]
        fsub dword ptr [edx + 4]
        fstp dword ptr [ecx + 4]
    }
}

} // namespace h2::impl
