// ZMotionBlur vtable slot 55 -- 0x0042EEA0 -- record the current pose (position + 3x3 matrix) for the object keyed by this+0x8, drawing interpolated blur steps from the previous pose first.
//
//   uint32_t __thiscall ZMotionBlur_vf055(ZMotionBlur* this, IRenderer* obj, uint32_t flag, const float mat[9], const float pos[3]);   // RET 16; EAX = see below
//
// if (flag == 0) return 0;                                         (EAX = flag = 0: `mov eax,[esp+0x44] ; test eax,eax ; jz`)
// e = 0x0042F110(this, this->0x8, 0)                               (__thiscall, RET 8: finds / creates the history entry for the key (this->0x8, 0); null when the table (16 entries) is full)
// if (!e) return 0;                                                (EAX = the null result)
// if (e->0x40 == 0) {                                              (byte: "entry already saved this frame" -> skip the blur)
//     n = ftol(dist(pos, e + 0xC) * [0x0063B62C] + [0x0063B7E8])   (0x005C1E00: register call ECX = pos, EDX = e+0xC, distance in ST0; then FMUL m32 (0.25f), FADD m32 (1.0f) and the real
//                                                                   __ftol 0x005A145C: truncating FISTP, EAX = the low 32 bits)
//     step = (float)([0x0063B7E8] / (double)(uint32_t)n)           (FILD qword [n, 0] ; FDIVR m32 ; FSTP m32: n is treated as UNSIGNED, n == 0 gives +inf)
//     t = 1.0f;  count = min(n, 16) (unsigned);
//     for (; count != 0; --count) {                                (nothing at all when count == 0)
//         0x005C2C10(ECX = outA, EDX = e + 0xC, pos, t)            (register call + 2 stack args, RET 8: outA[3] = lerp(e->pos, *pos, t))
//         0x005C2650(ECX = outB, EDX = e + 0x18, mat, t)           (register call + 2 stack args, RET 8: outB[9] = blend(e->mat, *mat, t))
//         obj->vf93(this->0x8, outB, outA)                         (vtable slot 93 = [vtable+0x174], 3 stack args; this->0x8 is RE-READ every iteration; result ignored)
//         t = (float)(t - step)                                    (FLD t ; FSUB step ; FSTP t, in the same x87 precision as the game)
//     }
// }
// e->0x40 = 0;  0x005C2080(ECX = e + 0x18, EDX = mat)              (copies 9 dwords: the new matrix)
// e->0xC = pos[0]; e->0x10 = pos[1]; e->0x14 = pos[2]              (read and stored one by one, in this order)
// return pos[1]                                                    (EAX = the dword loaded by `mov eax,[ebx+4]`; the later `mov ecx,[ebx+8]` does not touch EAX)
//
// LOCALS (R2): the original's frame is 0x3C bytes; the two buffers handed to game code are outA = 3 dwords and outB = 9 dwords directly above it (E-0x30 and E-0x24). The two buffers
// are declared adjacent as in the original; each callee writes exactly its 12 / 36 bytes.
// x87: the three float sequences (distance -> count, 1/count, t -= step) are executed by the same instructions in small naked helpers, so rounding / exceptions follow the live FPU's
// precision control exactly as in the game. __ftol and 0x005C1E00 (ST0 result) are called for real.
// EAX: every path of the original has written the whole of EAX before its RET (no entry-EAX dependence); the callees whose results reach EAX do not exist (the EAX at the RET is a load).
// Verified in the function lab (tests/lab/ZMotionBlur_vf055.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// n = __ftol(dist(a, b) * [0x63B62C] + [0x63B7E8]): ECX = a, EDX = b, call fnDist (ST0 = distance), FMUL m32, FADD m32, call fnFtol (EAX = low dword of the truncated value).
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf055_StepCount(uintptr_t fnDist, uintptr_t fnFtol, const void* a, const void* b) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 12]
        mov  edx, [esp + 16]
        call eax
        mov  ecx, 0x0063B62C
        fmul dword ptr [ecx]
        mov  ecx, 0x0063B7E8
        fadd dword ptr [ecx]
        mov  eax, [esp + 8]
        call eax
        ret  16
    }
}
// step bits = float( [0x63B7E8] / (double)(uint64)(n, 0) ):  FILD qword [n,0] ; FDIVR m32 ; FSTP m32
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf055_StepBits(uint32_t n) {
    __asm {
        mov   eax, [esp + 4]
        push  0
        push  eax
        fild  qword ptr [esp]
        mov   ecx, 0x0063B7E8
        fdivr dword ptr [ecx]
        fstp  dword ptr [esp]
        pop   eax
        add   esp, 4
        ret   4
    }
}
// t' bits = float(t - step): FLD t ; FSUB step ; FSTP t
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf055_SubBits(uint32_t t, uint32_t step) {
    __asm {
        fld   dword ptr [esp + 4]
        fsub  dword ptr [esp + 8]
        fstp  dword ptr [esp + 4]
        mov   eax, [esp + 4]
        ret   8
    }
}
struct ZMotionBlur_vf055_Locals {   // the original's frame above the saved `this`: outA at E-0x30 (12 bytes), outB at E-0x24 (36 bytes), adjacent
    uint32_t a[3];
    uint32_t b[9];
};
} // namespace

uint32_t __fastcall ZMotionBlur_vf055(void* self, void* /*edx*/, void* obj, uint32_t flag, const void* mat, const void* pos) {
    if (flag == 0u) return 0u;
    uint8_t* const e = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0042F110, self, rd<uint32_t>(self, 0x8), 0u)));
    if (e == nullptr) return 0u;
    if (rd<uint8_t>(e, 0x40) == 0u) {
        const uint32_t n = ZMotionBlur_vf055_StepCount(h2::resolveCall(0x005C1E00), h2::resolveCall(0x005A145C), pos, e + 0xC);
        const uint32_t step = ZMotionBlur_vf055_StepBits(n);
        uint32_t t = 0x3F800000u;
        uint32_t count = n > 0x10u ? 0x10u : n;
        if (count != 0u) {
            ZMotionBlur_vf055_Locals loc;
            do {
                reinterpret_cast<void(__fastcall*)(void*, const void*, const void*, uint32_t)>(h2::resolveCall(0x005C2C10))(loc.a, e + 0xC, pos, t);
                reinterpret_cast<void(__fastcall*)(void*, const void*, const void*, uint32_t)>(h2::resolveCall(0x005C2650))(loc.b, e + 0x18, mat, t);
                h2::vcall<uint32_t>(obj, 93, rd<uint32_t>(self, 0x8), &loc.b[0], &loc.a[0]);
                t = ZMotionBlur_vf055_SubBits(t, step);
                --count;
            } while (count != 0u);
        }
    }
    wr<uint8_t>(e, 0x40, 0);
    reinterpret_cast<void(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C2080))(e + 0x18, mat);
    const uint32_t p0 = rd<uint32_t>(pos, 0);
    wr<uint32_t>(e, 0xC, p0);
    const uint32_t p1 = rd<uint32_t>(pos, 4);
    wr<uint32_t>(e, 0x10, p1);
    const uint32_t p2 = rd<uint32_t>(pos, 8);
    wr<uint32_t>(e, 0x14, p2);
    return p1;
}

} // namespace h2::impl
