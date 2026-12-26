// ZBloodStains vtable slot 131 -- 0x0044DF90 -- age one stain (index idx): subtract the frame time from its lifetime, scale/fade the floats of its sub-records and report them to the manager.
//
//   uint32_t __thiscall ZBloodStains_vf131(ZBloodStains* this, uint32_t idx);          // RET 4; EAX: see the three exits below
//
// sys = [0x006A8C64];  eng = sys->0x98;                                  // g_pSysInterface (global POINTER, used unchecked; read once at entry, again after the first compare, and a third time at the end)
// dl = eng->0xB9C (byte);  if (dl != 0) return eng;                      // exit 1: EAX = eng (only DL was written)
// fld [this+0x627C+idx*4]; fcomp [0x0063B628]; fnstsw ax; test ah,5; jnp exit
//                                                                        // exit 2: when exactly one of C0 / C2 is set after `test ah,5` (parity flag clear): the float is LESS than the constant
//                                                                        //         (C0 only = 1; C2 alone = 4 cannot come out of an FCOM, it is kept for fidelity);  EAX = (eng & 0xFFFF0000) | x87 status word
// this->0x627C[idx] -= sys->0x40;                                        // FLD [..]; FSUB [ecx+0x40] (ECX = sys: the original keeps the first sys value); FSTP [..]
// id = this->0x4C[idx];  n = ([0x006A8C64]->0x18A0->0x18).vf51(id);      // vtable +0xCC, 1 stack arg
// buf = this + 0x27C + idx*0x300;
// for (r = 0; r < n; ++r) for (j = 0; j < 6; ++j) {                      // 6 floats per 0x18-byte record
//     x = buf[r*6+j];  x = (x > [0x0063B7F0] (strict, ordered: `test ah,0x41` clear)) ? ((x - K) * this->0x62FC) + K  :  this->0x62FC * x;     K = [0x0063B7E8]   (x87, in __asm)
// }
// ([0x006A8C64]->0x18A0->0x18).vf18(id, 8, buf, n*3);                    // vtable +0x48, 4 stack args
// o = this->0x40[idx];  o->0x3C |= 0x01000000;  return o->0x3C;          // exit 3: EAX = the stored value
// Callee-EAX: the vf51 result n is used as a loop count / multiplied (full register); the audit finds no leaky slot-51 / slot-18 target. No call result reaches EAX.
// The loop counter lives in the original's argument slot and the buffer pointer in its saved-ECX slot (stack, not observable). Global read: 0x006A8C64 (pointer, three reads).
// Verified in the function lab (tests/lab/ZBloodStains_vf131.cpp), at precision control 24, 53 and 64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld dword ptr [a] ; fcomp dword ptr [k] ; fnstsw ax   -> the x87 status word (16 bits)
uint32_t StnCmp(const float* a, const uint32_t* k) {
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
// FLD [a]; FSUB [dt]; FSTP [a]
void StnSub(float* a, const float* dt) {
    __asm {
        mov   eax, a
        mov   ecx, dt
        fld   dword ptr [eax]
        fsub  dword ptr [ecx]
        fstp  dword ptr [eax]
    }
}
// FLD [e]; FCOMP [k2]; fnstsw; test ah,0x41; jnz L1; FLD [e]; FSUB [k1]; FMUL [scale]; FADD [k1]; jmp L2; L1: FLD [scale]; FMUL [e]; L2: FSTP [e]
void StnElem(float* e, const float* scale, uint32_t k2, uint32_t k1) {
    __asm {
        mov   edx, e
        mov   ecx, scale
        fld   dword ptr [edx]
        fcomp dword ptr [k2]
        fnstsw ax
        test  ah, 0x41
        jnz   L1
        fld   dword ptr [edx]
        fsub  dword ptr [k1]
        fmul  dword ptr [ecx]
        fadd  dword ptr [k1]
        jmp   L2
    L1:
        fld   dword ptr [ecx]
        fmul  dword ptr [edx]
    L2:
        fstp  dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZBloodStains_vf131(void* self, void* /*edx*/, uint32_t idx) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t sysv = h2::g<uint32_t>(0x006A8C64);
    const uint32_t engv = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(sysv)), 0x98);
    const uint8_t dl = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(engv)), 0xB9C);
    if (dl != 0) return engv;
    float* const a = reinterpret_cast<float*>(me + 0x627Cu + idx * 4u);
    const uint32_t k0 = h2::g<uint32_t>(0x0063B628);
    const uint32_t sw = StnCmp(a, &k0);
    const uint32_t cc = (sw >> 8) & 5u;                          // test ah,5 ; jnp: exit when the parity flag is clear = exactly one of the two bits set
    if (cc == 1u || cc == 4u) return (engv & 0xFFFF0000u) | sw;
    StnSub(a, reinterpret_cast<const float*>(static_cast<uintptr_t>(sysv) + 0x40u));
    void* const sys2 = h2::gp(0x006A8C64);
    void* const ids = h2::rdp(self, 0x4C);
    const uint32_t id = h2::rd<uint32_t>(ids, idx * 4u);
    void* const holder = h2::rdp(h2::rdp(sys2, 0x18A0), 0x18);
    const uint32_t n = h2::vcall<uint32_t>(holder, 51, id);
    uint8_t* const buf = me + ((idx + idx * 2u) << 8) + 0x27Cu;
    if (n != 0) {
        const uint32_t k2 = h2::g<uint32_t>(0x0063B7F0);
        const uint32_t k1 = h2::g<uint32_t>(0x0063B7E8);
        uint8_t* e = buf;
        uint32_t cnt = n;
        do {
            for (uint32_t j = 0; j < 6; ++j) StnElem(reinterpret_cast<float*>(e + j * 4u), reinterpret_cast<const float*>(me + 0x62FC), k2, k1);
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
