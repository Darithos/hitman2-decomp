// ZBoxPrimitive vtable slot 93 -- 0x0044BD70 -- box-versus-box overlap test: build an identity transform in a local frame and hand it, with this->+0x18, to the OBB test 0x005C4D00.
//
//   uint32_t __thiscall ZBoxPrimitive_vf093(ZBoxPrimitive* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = the result of 0x005C4D00, see below
//
// local frame (0x30 bytes, as in the original `sub esp,0x30`): vec[3] at +0x00 = {0,0,0}, matrix[9] at +0x0C
// 0x005C2BE0(matrix)                     (__thiscall, no stack args; writes the 3x3 identity: 9 dwords = the whole 36-byte region up to the end of the frame)
// return 0x005C4D00(ecx = matrix, edx = vec, stack: this + 0x18, a1, a2, a3)    (custom register convention: ECX and EDX are INPUTS, 4 stack args, callee pops 0x10)
//
// 0x005C4D00 reads EDX (it saves it first thing), so it is called through a __fastcall function pointer: ECX = matrix, EDX = vec, the 4 stack args in the original's push order
// (this+0x18 pushed last = first). Its result stays in EAX at the RET: it is a full 32-bit 0 or 1 on every one of its 16 returns (`mov eax,1` / `xor eax,eax` / `setne al`
// after `mov eax,1` or `xor eax,eax`, with `xor al,al` only on a 0/1 value), so a plain call returns it exactly; no entry-EAX dependence (it overwrites EAX first).
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf093.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_vf093(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t frame[12];                                                   // 0x30 bytes like the original: vec[3] + matrix[9] (36 bytes for the 0x005C2BE0 write)
    frame[0] = 0;
    frame[1] = 0;
    frame[2] = 0;
    uint32_t* const matrix = frame + 3;
    h2::callThis<void>(0x005C2BE0, matrix);
    typedef uint32_t(__fastcall * ObbFn)(void* matrix /*ECX*/, void* vec /*EDX*/, void* boxHalf, uint32_t a1, uint32_t a2, uint32_t a3);
    return reinterpret_cast<ObbFn>(h2::resolveCall(0x005C4D00))(matrix, frame, static_cast<uint8_t*>(self) + 0x18, a1, a2, a3);
}

} // namespace h2::impl
