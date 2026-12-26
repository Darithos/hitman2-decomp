// ConstrainedParticleSystem constructor (2-argument overload: mode, particle count) -- 0x004DFF70 -- allocate and initialise the particle / constraint tables and register the console commands.
//
//   ConstrainedParticleSystem* __thiscall ConstrainedParticleSystem_ctor_004DFF70(ConstrainedParticleSystem* this, int mode, int count);   // RET 8; EAX = this
//
// 1. stores, in this order: [0x00]=0x00653A4C  [0x61]=0xBF800000  [0x1C] [0x20] [0x24] [0x59] byte[0x08] byte[0x09] byte[0x0E] [0x0A] [0x5D] [0x0F] [0x13] [0x17] [0x34] [0x30] [0x2C] [0x28] = 0
// 2. count == 0  ->  return this (nothing else happens: no allocation, no console command).
// 3. [0x28] = count;  A = cdecl 0x004DFA10(count * 0x34);     (the 0x34-byte particle records)
//    if (A) { for (i = count-1 >= 0 ? count : 0 times) callThis(0x004DEF20, A + 0x34*i) }      (record constructor, RET 0; signed test of count-1, so a negative count builds nothing)
//    n = [0x28];  [0x0F] = A (0 when the allocation failed);  [0x2C] = n*4;
//    B = cdecl 0x004DFA10(n * 0x30);  if (B) for (j = 0; j < n*4; ++j) callThis(0x004DF140, B + 0xC*j);     (12-byte records, RET 0; the real callee only touches ECX and EAX)
//    [0x13] = B (0 on failure);  [0x30] = 0x96;
//    C = cdecl 0x004DFA10(0x708);  if (C) for (k = 0; k < 150; ++k) callThis(0x004DF140, C + 0xC*k);     [0x17] = C (0 on failure)
//    byte[0x1B] = 0;  if (mode == 3) { byte[0x50] = 0; byte[0x1B] = 1; }
// 4. for (i = 0; i < [0x28] (re-read each time, signed); ++i) { rec = [0x0F] + 0x34*i;  rec[0]=rec[0xC];  rec[4]=rec[0x10];  rec[8]=rec[0x14]; }   (skipped when [0x28] <= 0)
// 5. callThis(0x004E3D40, ECX)  with ECX = [0x0F] + 0x34*(number of records processed in 4)  (the loop pointer the original leaves in ECX; = [0x0F] when the loop did not run), return this.
// EAX AT THE RET: `mov eax,esi` -- the object pointer (every exit: the count == 0 early exit and the normal exit).
// NOTE: the original assumes 0x004DF140 preserves ECX and EDX (it does: `mov eax,ecx; mov [eax+4],-1; mov [eax],-1; mov [eax+8],0; ret`), and keeps B in EDX across the loop; the
// C++ keeps B in a local, which is the same value. The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// A NULL [0x0F] with count > 0 (first allocation failed) would fault in step 4 in the original too; it is faithfully not guarded.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_ctor_004DFF70.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_ctor_004DFF70(void* self, void* /*edx*/, uint32_t mode, uint32_t count) {
    const uint32_t selfBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 0x00, 0x00653A4Cu);
    wr<uint32_t>(self, 0x61, 0xBF800000u);
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x20, 0u);
    wr<uint32_t>(self, 0x24, 0u);
    wr<uint32_t>(self, 0x59, 0u);
    wr<uint8_t>(self, 0x08, 0);
    wr<uint8_t>(self, 0x09, 0);
    wr<uint8_t>(self, 0x0E, 0);
    wr<uint32_t>(self, 0x0A, 0u);
    wr<uint32_t>(self, 0x5D, 0u);
    wr<uint32_t>(self, 0x0F, 0u);
    wr<uint32_t>(self, 0x13, 0u);
    wr<uint32_t>(self, 0x17, 0u);
    wr<uint32_t>(self, 0x34, 0u);
    wr<uint32_t>(self, 0x30, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x28, 0u);
    if (count == 0u) return selfBits;

    wr<uint32_t>(self, 0x28, count);
    const uint32_t a = h2::callCdecl<uint32_t>(0x004DFA10, count * 0x34u);
    uint32_t arr = 0u;
    if (a != 0u) {
        if (static_cast<int32_t>(count - 1u) >= 0) {
            uint32_t n = count;
            uint32_t rec = a;
            do {
                h2::callThis<uint32_t>(0x004DEF20, P(rec));
                rec += 0x34u;
                --n;
            } while (n != 0u);
        }
        arr = a;
    }

    uint32_t n4 = rd<uint32_t>(self, 0x28);
    n4 <<= 2;
    const uint32_t bytesB = (n4 + n4 * 2u) << 2;
    wr<uint32_t>(self, 0x0F, arr);
    wr<uint32_t>(self, 0x2C, n4);
    const uint32_t b = h2::callCdecl<uint32_t>(0x004DFA10, bytesB);
    uint32_t arrB = 0u;
    if (b != 0u) {
        if (static_cast<int32_t>(n4 - 1u) >= 0) {
            uint32_t n = n4;
            uint32_t rec = b;
            do {
                h2::callThis<uint32_t>(0x004DF140, P(rec));
                rec += 0xCu;
                --n;
            } while (n != 0u);
        }
        arrB = b;
    }

    wr<uint32_t>(self, 0x13, arrB);
    wr<uint32_t>(self, 0x30, 0x96u);
    const uint32_t cc = h2::callCdecl<uint32_t>(0x004DFA10, 0x708u);
    uint32_t arrC = 0u;
    if (cc != 0u) {
        uint32_t n = 0x96u;
        uint32_t rec = cc;
        do {
            h2::callThis<uint32_t>(0x004DF140, P(rec));
            rec += 0xCu;
            --n;
        } while (n != 0u);
        arrC = cc;
    }

    wr<uint32_t>(self, 0x17, arrC);
    wr<uint8_t>(self, 0x1B, 0);
    if (mode == 3u) {
        wr<uint8_t>(self, 0x50, 0);
        wr<uint8_t>(self, 0x1B, 1);
    }

    const int32_t cnt = static_cast<int32_t>(rd<uint32_t>(self, 0x28));
    uint32_t ecx = rd<uint32_t>(self, 0x0F);
    if (cnt > 0) {
        uint32_t eax = ecx + 0x14u;
        uint32_t k = 0u;
        for (;;) {
            wr<uint32_t>(P(ecx), 0, rd<uint32_t>(P(eax - 8u), 0));
            wr<uint32_t>(P(eax - 0x10u), 0, rd<uint32_t>(P(eax - 4u), 0));
            wr<uint32_t>(P(eax - 0x0Cu), 0, rd<uint32_t>(P(eax), 0));
            const int32_t lim = static_cast<int32_t>(rd<uint32_t>(self, 0x28));
            ecx += 0x34u;
            eax += 0x34u;
            ++k;
            if (!(static_cast<int32_t>(k) < lim)) break;
        }
    }
    h2::callThis<uint32_t>(0x004E3D40, P(ecx));
    return selfBits;
}

} // namespace h2::impl
