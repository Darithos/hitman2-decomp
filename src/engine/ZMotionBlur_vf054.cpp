// ZMotionBlur vtable slot 54 -- 0x0042EFC0 -- like slot 55 but the history entry is keyed by two caller-supplied dwords, and each blur step is drawn for one of the 16 stored dwords at this+0x470.
//
//   uint32_t __thiscall ZMotionBlur_vf054(ZMotionBlur* this, uint32_t key1, uint32_t key2, IRenderer* obj, uint32_t flag, const float mat[9], const float pos[3], uint32_t unused);
//   // RET 28 (7 stack arguments; the 7th is never read); EAX = see below
//
// if (flag == 0) return 0;                                         (EAX = flag = 0: `mov eax,[esp+0x44] ; test eax,eax ; jz`)
// e = 0x0042F110(this, key1, key2)                                 (__thiscall, RET 8: finds / creates the history entry for the key; null when the table (16 entries) is full)
// if (!e) return 0;                                                (EAX = the null result)
// if (e->0x40 == 0) {                                              (byte: "entry already saved this frame" -> skip the blur)
//     n = ftol(dist(pos, e + 0xC) * [0x0063B62C] + [0x0063B7E8])   (0x005C1E00: register call ECX = pos, EDX = e+0xC, distance in ST0; then FMUL m32 (0.25f), FADD m32 (1.0f) and the real
//                                                                   __ftol 0x005A145C: truncating FISTP, EAX = the low 32 bits)
//     step = (float)([0x0063B7E8] / (double)(uint32_t)n)           (FILD qword [n, 0] ; FDIVR m32 ; FSTP m32: n is treated as UNSIGNED, n == 0 gives +inf)
//     t = 1.0f;  count = min(n, 16) (unsigned);  slot = this + 0x470;
//     for (; count != 0; --count, slot += 4) {                     (nothing at all when count == 0)
//         0x005C2C10(ECX = outA, EDX = e + 0xC, pos, t)            (register call + 2 stack args, RET 8: outA[3] = lerp(e->pos, *pos, t))
//         0x005C2650(ECX = outB, EDX = e + 0x18, mat, t)           (register call + 2 stack args, RET 8: outB[9] = blend(e->mat, *mat, t))
//         f8 = this->0x8                                           (RE-READ every iteration, as are *(f8 + 0x4C) and *slot)
//         obj->vf92(*slot, outB, outA, f8 + 0x30, float(*(f8 + 0x4C)))     (vtable slot 92 = [vtable+0x170], 5 stack args; the float is passed by value, copied with FLD/FSTP; result ignored)
//         t = (float)(t - step)                                    (FLD t ; FSUB step ; FSTP t, in the same x87 precision as the game)
//     }
// }
// e->0x40 = 0;  0x005C2080(ECX = e + 0x18, EDX = mat)              (copies 9 dwords: the new matrix)
// e->0xC = pos[0]; e->0x10 = pos[1]; e->0x14 = pos[2]              (read and stored one by one, in this order)
// return pos[2]                                                    (EAX = the dword loaded by the last `mov eax,[ebx+8]`)
//
// LOCALS (R2): the original's frame is 0x34 bytes plus pushes; the two buffers handed to game code are outA = 3 dwords and outB = 9 dwords directly above it (E-0x30 and E-0x24). Declared
// adjacent as in the original; each callee writes exactly its 12 / 36 bytes.
// x87: the float sequences (distance -> count, 1/count, t -= step, and the FLD/FSTP copy of the float argument) are executed by the same instructions as the original's, in small
// naked helpers (so rounding, quieting of a signalling NaN and the sticky exception flags of the live FPU are the same as in the game). __ftol and 0x005C1E00 (ST0 result) are called for real.
// EAX: every path of the original has written the whole of EAX before its RET (no entry-EAX dependence).
// Verified in the function lab (tests/lab/ZMotionBlur_vf054.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// n = __ftol(dist(a, b) * [0x63B62C] + [0x63B7E8]): ECX = a, EDX = b, call fnDist (ST0 = distance), FMUL m32, FADD m32, call fnFtol (EAX = low dword of the truncated value).
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf054_StepCount(uintptr_t fnDist, uintptr_t fnFtol, const void* a, const void* b) {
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
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf054_StepBits(uint32_t n) {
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
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf054_SubBits(uint32_t t, uint32_t step) {
    __asm {
        fld   dword ptr [esp + 4]
        fsub  dword ptr [esp + 8]
        fstp  dword ptr [esp + 4]
        mov   eax, [esp + 4]
        ret   8
    }
}
// float copy as the original does it: FLD m32 ; FSTP m32 (a signalling NaN comes out quieted; the FPU's sticky invalid / denormal flags are raised exactly as in the original)
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf054_FldFst(uint32_t bits) {
    __asm {
        fld   dword ptr [esp + 4]
        fstp  dword ptr [esp + 4]
        mov   eax, [esp + 4]
        ret   4
    }
}
struct ZMotionBlur_vf054_Locals {   // the original's frame: outA at E-0x30 (12 bytes), outB at E-0x24 (36 bytes), adjacent
    uint32_t a[3];
    uint32_t b[9];
};
} // namespace

uint32_t __fastcall ZMotionBlur_vf054(void* self, void* /*edx*/, uint32_t key1, uint32_t key2, void* obj, uint32_t flag, const void* mat, const void* pos, uint32_t /*unused*/) {
    if (flag == 0u) return 0u;
    uint8_t* const e = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0042F110, self, key1, key2)));
    if (e == nullptr) return 0u;
    if (rd<uint8_t>(e, 0x40) == 0u) {
        const uint32_t n = ZMotionBlur_vf054_StepCount(h2::resolveCall(0x005C1E00), h2::resolveCall(0x005A145C), pos, e + 0xC);
        const uint32_t step = ZMotionBlur_vf054_StepBits(n);
        uint32_t t = 0x3F800000u;
        uint32_t count = n > 0x10u ? 0x10u : n;
        if (count != 0u) {
            ZMotionBlur_vf054_Locals loc;
            const uint8_t* slot = static_cast<const uint8_t*>(self) + 0x470;
            do {
                reinterpret_cast<void(__fastcall*)(void*, const void*, const void*, uint32_t)>(h2::resolveCall(0x005C2C10))(loc.a, e + 0xC, pos, t);
                reinterpret_cast<void(__fastcall*)(void*, const void*, const void*, uint32_t)>(h2::resolveCall(0x005C2650))(loc.b, e + 0x18, mat, t);
                uint8_t* const f8 = static_cast<uint8_t*>(rdp(self, 0x8));
                const uint32_t fl = ZMotionBlur_vf054_FldFst(rd<uint32_t>(f8, 0x4C));
                h2::vcall<uint32_t>(obj, 92, rd<uint32_t>(slot, 0), &loc.b[0], &loc.a[0], f8 + 0x30, fl);
                t = ZMotionBlur_vf054_SubBits(t, step);
                slot += 4;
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
    (void)p1;
    return p2;
}

} // namespace h2::impl
