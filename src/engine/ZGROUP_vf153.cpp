// ZGROUP::vf153 -- 0x00440650 -- call vf0 on this. (The original also computes four float3 sums/differences of the vectors at this->0x8 + 0x30 / + 0x40
// into stack locals that are never read, one pair before and one pair after the call -- the second pair only when this->0x8->0x4C differs from the
// float at 0x0063B7F0. Their results have no effect outside the stack frame, but the x87 instructions that compute them leave sticky exception flags in the
// FPU status word, which the original then returns in AX: they ARE executed here, with the same instruction sequence.)
//
//   uint32_t __thiscall ZGROUP_vf153(ZGROUP* this);                                                   // RET; RETURNS EAX (callers use it, 2 call sites): see below
//
// this.vf0();   then   fld [this->0x8 + 0x4C]; fcomp [0x0063B7F0]; fnstsw ax
// EAX AT THE RET:
//   equal (C3 set, C2 clear -- the original's `test ah,0x44 / jnp` skips the second pair): `fnstsw ax` is the last write to EAX, so EAX = (vf0 result & 0xFFFF0000) |
//     the LIVE x87 status word (C0/C2/C3 of the compare, TOP, sticky exception flags). Reproducible because the same instructions run on the same FPU
//     (including the dead first-pair arithmetic, whose sticky flags are part of the word).
//   not equal / unordered: the second pair is computed and EAX = the address of the original's own stack local at [esp+0x38] (the first float3 of the second
//     pair). That is a dangling stack address: it cannot be reproduced by value; this implementation returns the address of its own local of the same role.
// Verified in the function lab (tests/lab/ZGROUP_vf153.cpp): the lab compares the call log, every byte of the mock objects and (after `fnclex`, on the equal
// path) all 32 bits of EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

// dst[0..2] = a[0..2] + b[0..2], with exactly the original's x87 sequence (three FLD/FADD pairs, FXCH ST2, three FSTP).
static __declspec(noinline) void zgroup153_addVec3(float* dst, const float* a, const float* b) {
    __asm {
        mov ecx, dst
        mov edx, a
        mov eax, b
        fld dword ptr [edx]
        fadd dword ptr [eax]
        fld dword ptr [edx + 4]
        fadd dword ptr [eax + 4]
        fld dword ptr [edx + 8]
        fadd dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}

// dst[0..2] = a[0..2] - b[0..2], same shape.
static __declspec(noinline) void zgroup153_subVec3(float* dst, const float* a, const float* b) {
    __asm {
        mov ecx, dst
        mov edx, a
        mov eax, b
        fld dword ptr [edx]
        fsub dword ptr [eax]
        fld dword ptr [edx + 4]
        fsub dword ptr [eax + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}

// fld [p]; fcomp [0x0063B7F0]; fnstsw ax  -> the 16-bit status word
static __declspec(noinline) uint32_t zgroup153_cmpStatus(const float* p) {
    const float* const k = reinterpret_cast<const float*>(0x0063B7F0);
    uint32_t sw;
    __asm {
        mov ecx, p
        mov edx, k
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov sw, eax
    }
    return sw;
}

uint32_t __fastcall ZGROUP_vf153(void* self, void* /*edx*/) {
    float firstSum[3], firstDiff[3], secondSum[3], secondDiff[3];       // the original's four 12-byte stack temporaries (at esp+0x2c, +0x14, +0x38, +0x20)
    {
        const uint8_t* o = static_cast<const uint8_t*>(rdp(self, 0x8));
        zgroup153_addVec3(firstSum, reinterpret_cast<const float*>(o + 0x30), reinterpret_cast<const float*>(o + 0x40));
    }
    {
        const uint8_t* o = static_cast<const uint8_t*>(rdp(self, 0x8));
        zgroup153_subVec3(firstDiff, reinterpret_cast<const float*>(o + 0x30), reinterpret_cast<const float*>(o + 0x40));
    }
    const uint32_t callResult = h2::vcall<uint32_t>(self, 0);
    const uint8_t* const owner = static_cast<const uint8_t*>(rdp(self, 0x8));
    const uint32_t sw = zgroup153_cmpStatus(reinterpret_cast<const float*>(owner + 0x4C));
    const uint32_t cc = (sw >> 8) & 0x44u;                              // test ah,0x44 ; jnp -> taken when an ODD number of C3/C2 bits is set (= equal)
    if (cc == 0x40u || cc == 0x04u) return (callResult & 0xFFFF0000u) | (sw & 0xFFFFu);
    zgroup153_addVec3(secondSum, reinterpret_cast<const float*>(owner + 0x30), reinterpret_cast<const float*>(owner + 0x40));
    {
        const uint8_t* o = static_cast<const uint8_t*>(rdp(self, 0x8));
        zgroup153_subVec3(secondDiff, reinterpret_cast<const float*>(o + 0x30), reinterpret_cast<const float*>(o + 0x40));
    }
    float* volatile const addr = &secondSum[0];                                 // (volatile: only to keep the compiler from warning about the dangling address)
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(addr));           // EAX = &local (see the header comment)
}

} // namespace h2::impl
