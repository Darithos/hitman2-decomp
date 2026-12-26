// ZBloodSplatters vtable slot 131 -- 0x0044DBE0 -- age one splatter (index idx): scale its float, scale the colour/alpha floats of its sub-records and report them to the manager.
//
//   uint32_t __thiscall ZBloodSplatters_vf131(ZBloodSplatters* this, uint32_t idx);          // RET 4; EAX: see the three exits below
//
// sys = [0x006A8C64];  eng = sys->0x98;                                  // g_pSysInterface (global POINTER, used unchecked; read once at entry and once more after the first compare)
// al = eng->0xB9C (byte);  if (al != 0) return (sys & 0xFFFFFF00) | al;  // exit 1: AL replaced in EAX (EAX = sys); nothing else touched
// fld [this+0xD8+idx*4]; fcomp [0x0063BD34]; fnstsw ax; test ah,0x41; jnz exit
//                                                                        // exit 2: only when the float is NOT strictly greater than the constant (also NaN: C0|C2|C3);
//                                                                        //         EAX = (sys & 0xFFFF0000) | x87 status word (FNSTSW AX replaces AX; AL was 0)
// f = (K + b*a) / (K + a)   with a = this->0xD8[idx] (float), b = this->0x6388 (float), K = [0x0063B7E8]     -- the x87 sequence below (b*a is stored to this->0xD8[idx]; the unrounded
//                                                                        // product stays in ST0 for the FADD, so the sequence is executed in __asm to keep the live precision control)
// id = this->0x4C[idx];  n = ([0x006A8C64]->0x18A0->0x18).vf51(id);      // vtable +0xCC, 1 stack arg; the manager object is read through the global again (second read)
// buf = this + 0x388 + idx*0x300;
// for (r = 0; r < n; ++r) for (j = 0; j < 3; ++j) buf[r*6 + j*2] *= f;   // floats at +0, +8, +0x10 of each 0x18-byte record (FLD f; FMUL [elem]; FSTP [elem])
// ([0x006A8C64]->0x18A0->0x18).vf18(id, 8, buf, n*3);                    // vtable +0x48, 4 stack args; third global read
// o = this->0x40[idx];  o->0x3C |= 0x01000000;  return o->0x3C;          // exit 3: EAX = the stored value
// Callee-EAX: the vf51 result n is used as a loop count / multiplied (full register); the audit finds no leaky slot-51 / slot-18 target. No call result reaches EAX: the three exits are
// computed values (the vf18 result is overwritten by the loads before `ret`).
// The loop counter lives in the original's argument slot and the float f in its saved-ECX slot (stack, not observable). Global read: 0x006A8C64 (pointer, three reads).
// Verified in the function lab (tests/lab/ZBloodSplatters_vf131.cpp), at precision control 24, 53 and 64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld dword ptr [a] ; fcomp dword ptr [k] ; fnstsw ax   -> the x87 status word (16 bits)
uint32_t SplCmp(const float* a, const uint32_t* k) {
    uint32_t sw;
    __asm {
        mov   eax, a
        mov   ecx, k
        fld   dword ptr [eax]
        fcomp dword ptr [ecx]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}
// FLD [a]; FLD [b]; FMUL [a]; FST [a]; FADD [k]; FXCH; FADD [k]; FDIVP; FSTP f      -> f = (k + b*a) / (k + a), the product rounded to float into [a]
float SplCalc(float* a, const float* b, const uint32_t* k) {
    float f;
    __asm {
        mov   eax, a
        mov   ecx, b
        mov   edx, k
        fld   dword ptr [eax]
        fld   dword ptr [ecx]
        fmul  dword ptr [eax]
        fst   dword ptr [eax]
        fadd  dword ptr [edx]
        fxch  st(1)
        fadd  dword ptr [edx]
        fdivp st(1), st
        fstp  dword ptr [f]
    }
    return f;
}
// FLD f ; FMUL [e] ; FSTP [e]
void SplMul(float* e, const float* f) {
    __asm {
        mov   eax, f
        mov   edx, e
        fld   dword ptr [eax]
        fmul  dword ptr [edx]
        fstp  dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZBloodSplatters_vf131(void* self, void* /*edx*/, uint32_t idx) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t sysv = h2::g<uint32_t>(0x006A8C64);
    void* const eng = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(sysv)), 0x98);
    const uint8_t al = h2::rd<uint8_t>(eng, 0xB9C);
    if (al != 0) return (sysv & 0xFFFFFF00u) | al;
    float* const a = reinterpret_cast<float*>(me + 0xD8u + idx * 4u);
    const uint32_t k0 = h2::g<uint32_t>(0x0063BD34);
    const uint32_t sw = SplCmp(a, &k0);
    if ((sw >> 8) & 0x41u) return (sysv & 0xFFFF0000u) | sw;
    const uint32_t k1 = h2::g<uint32_t>(0x0063B7E8);
    float f = SplCalc(a, reinterpret_cast<const float*>(me + 0x6388), &k1);
    void* const sys2 = h2::gp(0x006A8C64);
    void* const ids = h2::rdp(self, 0x4C);
    const uint32_t id = h2::rd<uint32_t>(ids, idx * 4u);
    void* const holder = h2::rdp(h2::rdp(sys2, 0x18A0), 0x18);
    const uint32_t n = h2::vcall<uint32_t>(holder, 51, id);
    uint8_t* const buf = me + ((idx + idx * 2u) << 8) + 0x388u;
    if (n != 0) {
        uint8_t* e = buf;
        uint32_t cnt = n;
        do {
            uint32_t j = 0;
            do {
                j += 2;
                SplMul(reinterpret_cast<float*>(e + j * 4u - 8u), &f);
            } while (static_cast<int32_t>(j) < 6);
            e += 0x18;
            --cnt;
        } while (cnt != 0);
    }
    void* const holder3 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    h2::vcall<uint32_t>(holder3, 18, id, 8u, static_cast<void*>(buf), n * 3u);
    void* const o = h2::rdp(h2::rdp(self, 0x40), idx * 4u);
    const uint32_t fl = h2::rd<uint32_t>(o, 0x3C) | 0x01000000u;
    h2::wr<uint32_t>(o, 0x3C, fl);
    return fl;
}

} // namespace h2::impl
