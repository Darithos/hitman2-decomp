// ZRequireMatPosSpeed::Init -- 0x004B2E00 -- (zgeomparticle.cpp) read five 3-float vectors from the stream into this+0x72 / 0x7E / 0x8A / 0x96 / 0xA2, then set the vectors at +0x8A and +0x72
// to the constant 0x3C8EFA35 (a float, about 0.0174533 = pi/180).
//
//   uint32_t __thiscall ZRequireMatPosSpeed_Init(void* this, uint32_t a1, void* stream);    // RET 8; a1 (first stack argument) is not used, `stream` = [esp+0x18] = the SECOND argument
//
//   0x005C0C30(stream, &this[0x72]);  (stream, &this[0x7E]);  (stream, &this[0x8A]);  (stream, &this[0x96]);  r = 0x005C0C30(stream, &this[0xA2]);   // __thiscall, one pointer argument (RET 4)
//   x = 0x005C1EF0(&this[0x8A], 0x3C8EFA35);                    // __thiscall, one stack argument (RET 4): stores the float (three times) and NEVER writes EAX
//   return 0x005C1EF0(&this[0x72], 0x3C8EFA35);                 // EAX = whatever the callees leave: r (0x005C0C30 starts with `xor eax,eax`, always writes EAX), passed through both 0x005C1EF0 calls
//
// Callee-EAX rule: 0x005C1EF0 (31 bytes: fld/fstp x3 and `ret 4`) never writes EAX, so the function's EAX is the result of the last 0x005C0C30 call carried through two calls that leave it
// alone. Both 0x005C1EF0 calls go through a naked preload thunk (ECX, EAX = the previous result, one stack argument) and the lab mock is a naked pass-through that sometimes returns its entry
// EAX. The constant is passed as the raw dword 0x3C8EFA35 (a `push imm32` in the original). Verified in the function lab (tests/lab/ZRequireMatPosSpeed_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method with one stack argument that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZRequireMatPosSpeed_Init_T1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t ZRequireMatPosSpeed_Init_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZRequireMatPosSpeed_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005C0C30, stream, ZRequireMatPosSpeed_Init_u32(s + 0x72));
    h2::callThis<uint32_t>(0x005C0C30, stream, ZRequireMatPosSpeed_Init_u32(s + 0x7E));
    h2::callThis<uint32_t>(0x005C0C30, stream, ZRequireMatPosSpeed_Init_u32(s + 0x8A));
    h2::callThis<uint32_t>(0x005C0C30, stream, ZRequireMatPosSpeed_Init_u32(s + 0x96));
    const uint32_t r = h2::callThis<uint32_t>(0x005C0C30, stream, ZRequireMatPosSpeed_Init_u32(s + 0xA2));
    const uint32_t fn = static_cast<uint32_t>(h2::resolveCall(0x005C1EF0));
    const uint32_t x = ZRequireMatPosSpeed_Init_T1(fn, ZRequireMatPosSpeed_Init_u32(s + 0x8A), r, 0x3C8EFA35u);
    return ZRequireMatPosSpeed_Init_T1(fn, ZRequireMatPosSpeed_Init_u32(s + 0x72), x, 0x3C8EFA35u);
}

} // namespace h2::impl
