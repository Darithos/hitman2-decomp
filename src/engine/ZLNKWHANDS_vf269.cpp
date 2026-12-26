// ZLNKWHANDS vtable slot 269 -- 0x00481690 -- like vf268, but the line goes from the hands object's position (read from this+0x293 and refreshed by vf34) to the reference object's position, normalised to length 10000, and the physics object's answer decides the result.
//
//   uint32_t __thiscall ZLNKWHANDS_vf269(ZLNKWHANDS* this);          // plain RET; EAX = see below
//
// if (this->0x3C9 == 0) return 0;                                                   // EAX = 0 (xor eax,eax) on every failure exit
// esi = this.vf311();  if (esi == 0) return 0;                                      // vtable +0x4DC, no stack args
// if ((0x0046FDA0(this + 0x293, B) & 0xFF) == 0) return 0;                          // __thiscall, 1 stack arg (RET 4): copies this+0x2CC.. into B[0..2] unless the dword is 0x7FFFFFFF; only AL tested
// this.vf34(B);  esi.vf193(B);                                                      // vtable +0x88 and +0x304, 1 stack arg each (B is a 16-byte slot: 12 bytes + a pointer spill)
// obj = esi.vf201();  if (obj == 0) return 0;                                       // vtable +0x324, no stack args
// A = { *(obj->0x8 + 0x24), +0x28, +0x2C };  esi.vf34(A);                           // vtable +0x88, 1 stack arg (12-byte local, overwritten by the callee)
// C[k] = B[k] - A[k]  (x87: FLD [B] / FSUB [A] ..., FXCH ST2, three FSTP float);    // C: 12 bytes (+ 8 bytes of spills in the original frame)
// 0x005C1F70(C, 10000.0f /*0x461C4000*/);                                           // __thiscall, 1 stack arg (RET 4): C *= scale / |C| unless |C| == 0 (x87, its own FCOM)
// uint8_t M[0x70];  0x005C5CC0(M);                                                  // __thiscall: M[0x34] = 1.0f, M[0x44] = 0, M[0x6C] = 1
// M[0..2] = A;  M[3..5] = C;
// r = ([0x006A8C64]->0x98->0xAD8).vf177(M, 0, 2, -1, 1, 0);                         // vtable +0x2C4, 6 stack args (RET 0x18); the callee may write the whole 0x70-byte local; only AL is tested
// return (r & 0xFF) ? *(uint32_t*)(M + 0x44) : 0;                                   // EAX = the dword at M+0x44 (which the callee may have written), a FULL EAX
// Callee-EAX: every path ends in a full-EAX value (0 or a loaded dword); the AL-only results (0x46FDA0, vf177) are overwritten before the ret. 0x005C1F70 leaves AX = FPU status in EAX but its result is unused.
// Frame (R2): the original's 0xA0-byte frame holds A at +0x00 (12), C at +0x0C (12), two pointer spills, B at +0x20 (12 + a spill), M at +0x30 (0x70 bytes up to the return address); locals are sized from that.
// Global read: 0x006A8C64 (pointer, read once; the engine object at +0x98 is dereferenced for the +0xAD8 pointer). Verified in tests/lab/ZLNKWHANDS_vf269.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// dst[k] = a[k] - b[k], k = 0..2: the original's FLD [a] / FSUB [b] / FLD [a+4] / FSUB [b+4] / FLD [a+8] / FSUB [b+8] / FXCH ST2 / FSTP float x3 into dst
inline void ZLNKWHANDS_vf269_Sub3(uint32_t* dst, const uint32_t* a, const uint32_t* b) {
    __asm {
        mov  ecx, dst
        mov  edx, a
        mov  eax, b
        fld  dword ptr [edx]
        fsub dword ptr [eax]
        fld  dword ptr [edx + 4]
        fsub dword ptr [eax + 4]
        fld  dword ptr [edx + 8]
        fsub dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf269(void* self, void* /*edx*/) {
    if (h2::rd<uint8_t>(self, 0x3C9) == 0) return 0u;
    void* const esi = h2::vcall<void*>(self, 311);
    if (esi == nullptr) return 0u;
    uint32_t B[4];
    const void* const sub = static_cast<uint8_t*>(self) + 0x293;
    if ((h2::callThis<uint32_t>(0x0046FDA0, sub, B) & 0xFFu) == 0u) return 0u;
    h2::vcall<uint32_t>(self, 34, B);
    h2::vcall<uint32_t>(esi, 193, B);
    void* const obj = h2::vcall<void*>(esi, 201);
    if (obj == nullptr) return 0u;
    uint32_t A[3];
    const void* const src = h2::rdp(obj, 0x8);
    A[0] = h2::rd<uint32_t>(src, 0x24);
    A[1] = h2::rd<uint32_t>(src, 0x28);
    A[2] = h2::rd<uint32_t>(src, 0x2C);
    h2::vcall<uint32_t>(esi, 34, A);
    uint32_t C[5];
    ZLNKWHANDS_vf269_Sub3(C, B, A);
    h2::callThis<uint32_t>(0x005C1F70, C, 0x461C4000u);
    alignas(4) uint8_t M[0x70];
    h2::callThis<uint32_t>(0x005C5CC0, M);
    h2::wr<uint32_t>(M, 0x00, A[0]);
    h2::wr<uint32_t>(M, 0x04, A[1]);
    h2::wr<uint32_t>(M, 0x08, A[2]);
    h2::wr<uint32_t>(M, 0x0C, C[0]);
    h2::wr<uint32_t>(M, 0x10, C[1]);
    h2::wr<uint32_t>(M, 0x14, C[2]);
    const void* const phys = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    const uint32_t r = h2::vcall<uint32_t>(phys, 177, static_cast<void*>(M), 0u, 2u, 0xFFFFFFFFu, 1u, 0u);
    if ((r & 0xFFu) == 0u) return 0u;
    return h2::rd<uint32_t>(M, 0x44);
}

} // namespace h2::impl
