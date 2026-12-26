// ZCubeGrid vtable slot 110 -- 0x00438BA0 -- read the cube-grid description from a property stream: header (bounds), the table of 0x7C-byte cell records, and the bounding box of all cell corners.
//
//   uint32_t __thiscall ZCubeGrid_vf110(ZCubeGrid* this, void* stream);        // RET 4; EAX = the result of the last call (0x005BF900 on the stream), see below
//
// 0x0047E340(this, stream)                                   // stub (bare RET 4), result ignored
// size = 0x005C07E0(stream, &data)                           // thiscall RET 4: size of the property block; data = pointer to it (written through the pointer argument)
// if (size > 0) {                                            // signed: TEST EAX,EAX / JLE
//     d[0..7] = 8 dwords copied from data (rep movsd: the header)
//     if (d[0] != 0) {                                       // CMP [..],1 / JC: unsigned < 1 skips
//         N = (size - 0x20) / 0x7C  (the original's magic-multiply unsigned division: x*0x8421085 >> 32, (x-hi)/2+hi, >> 6)       [this+0x40] = N
//         [this+0x18] = d[2]; [this+0x1C] = d[3]; [this+0x20] = d[4];
//         p = 0x004DFA10(N' * 0x7C)  (N' = [this+0x40] re-read; cdecl allocator, EAX at the call = d[4]);   [this+0x3C] = p;  [this+0x38] = d[7]; [this+0x30] = d[5]; [this+0x34] = d[6];
//         copy [this+0x40]*0x7C bytes (re-read again) from data+0x20 to [this+0x3C] (re-read): rep movsd (count>>2) then rep movsb (count&3 = 0)
//     }
//     first = true;  for (i = 0; i != [this+0x40]; ++i) {    // N and the array [this+0x3C] re-read; the loop test re-reads [this+0x40] after each record
//         rec = [this+0x3C] + 0x7C*i;   if ((int8_t) rec[2] < 0) continue;                  // JS: negative flag byte skips the record
//         for (c = 0; c < 8; ++c) {                           // cur = (rec+0x10) + corner c at rec+0x1C+12c   (x87: FLD/FADD x3, FXCH ST2, three FSTPs)
//             if (first) { first = false; min = max = cur; }  // dword copies
//             else { 0x005C2610(ECX = &min, EDX = &cur) [min = cur where min > cur];  0x005C25D0(ECX = &max, EDX = &cur) [max = cur where max < cur] }     // register-argument helpers
//         }
//     }
//     [this+0x18..] = max - min  (x87 FLD/FSUB);   0x005C1EF0(this+0x18, 0.5f) [RET 4, scales the three floats];   [this+0x24..] = max - [this+0x18..]   (x87 FLD/FSUB)
// }
// if ([this+0x3C] == 0) {                                    // read after the block above (also reached directly when size <= 0)
//     p = 0x004DFA10(0x7C) [E = 0]; [this+0x3C] = p; zero 31 dwords (rep stosd);  [this+0x18] = [this+0x1C] = [this+0x20] = 100.0f; [this+0x40] = 1; word [rec] = 1; 24 dword stores of +-100.0f at rec+0x1C..0x78
//     (exact pattern in the code); [this+0x30] = [this+0x34] = [this+0x38] = 100.0f   (rec = [this+0x3C] re-read)
// }
// return 0x005BF900(stream)                                  // thiscall RET 0, E = [this+0x3C] (the array pointer, still in EAX from the test / re-read above)
//
// EAX AT THE RET: the result of 0x005BF900, untouched: that callee returns after a partial AL write for a 0xFF record (EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF), the EAX at its entry is the array
// pointer [this+0x3C]: the call goes through a naked preload thunk (ECX = stream, EAX = array pointer). The allocator results (stored) are called with the original's EAX too (d[4] / 0).
// NOT REPRODUCIBLE: when no record is processed (the table is empty or every record's flag byte is negative) the original computes this+0x18 / +0x24 from UNINITIALISED stack (min / max); here they
// are zero. The lab never drives this. Likewise sizes in 1..0x1F (size-0x20 wraps to a huge count) and a table pointer of 0 with a non-zero count are unchecked.
// x87: the three FLD/FADD / FLD/FSUB blocks are the original's instruction sequences in __asm helpers (the compares of 0x005C2610 / 0x005C25D0 run for real in the lab).
// Verified in the function lab (tests/lab/ZCubeGrid_vf110.cpp, at FNLAB_PC=24, 53 and 64). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }

// ECX = ecxv, EAX = eaxIn at the call; thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall Cgr_CallE0(uint32_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// cdecl callee with one stack argument (the caller pops it), EAX = eaxIn at the call
__declspec(naked) uint32_t __stdcall Cgr_CallC1(uint32_t fn, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        push dword ptr [esp + 12]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
// register-argument helper: ECX = dst, EDX = src
__declspec(naked) void __stdcall Cgr_VecFn(uint32_t fn, uint32_t ecxv, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// dst = a + b (FLD/FADD x3, FXCH ST2, FSTP x3)
__declspec(noinline) void Cgr_Add(float* dst, const float* a, const float* b) {
    __asm {
        mov  ecx, dst
        mov  edx, a
        mov  ebx, b
        fld  dword ptr [edx]
        fadd dword ptr [ebx]
        fld  dword ptr [edx + 4]
        fadd dword ptr [ebx + 4]
        fld  dword ptr [edx + 8]
        fadd dword ptr [ebx + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
// dst = a - b
__declspec(noinline) void Cgr_Sub(float* dst, const float* a, const float* b) {
    __asm {
        mov  ecx, dst
        mov  edx, a
        mov  ebx, b
        fld  dword ptr [edx]
        fsub dword ptr [ebx]
        fld  dword ptr [edx + 4]
        fsub dword ptr [ebx + 4]
        fld  dword ptr [edx + 8]
        fsub dword ptr [ebx + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
} // namespace

uint32_t __fastcall ZCubeGrid_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t st = A(stream);
    h2::callThis<uint32_t>(0x0047E340, self, st);
    uint32_t outp[2] = {0u, 0u};
    const int32_t size = static_cast<int32_t>(h2::callThis<uint32_t>(0x005C07E0, stream, A(outp)));
    if (size > 0) {
        const uint8_t* const data = static_cast<const uint8_t*>(P(outp[0]));
        uint32_t d[8];
        for (int i = 0; i < 8; ++i) d[i] = rd<uint32_t>(data, 4 * i);                              // rep movsd
        if (d[0] >= 1u) {
            const uint32_t x = static_cast<uint32_t>(size) - 0x20u;
            const uint32_t hi = static_cast<uint32_t>((static_cast<uint64_t>(x) * 0x08421085ull) >> 32);
            const uint32_t n = ((((x - hi) >> 1) + hi) >> 6);
            wr<uint32_t>(self, 0x40, n);
            wr<uint32_t>(self, 0x18, d[2]);
            wr<uint32_t>(self, 0x1C, d[3]);
            wr<uint32_t>(self, 0x20, d[4]);
            const uint32_t p = Cgr_CallC1(h2::resolveCall(0x004DFA10), d[4], rd<uint32_t>(self, 0x40) * 0x7Cu);
            wr<uint32_t>(self, 0x3C, p);
            wr<uint32_t>(self, 0x38, d[7]);
            wr<uint32_t>(self, 0x30, d[5]);
            wr<uint32_t>(self, 0x34, d[6]);
            const uint32_t bytes = rd<uint32_t>(self, 0x40) * 0x7Cu;
            volatile uint32_t* dst = static_cast<volatile uint32_t*>(rdp(self, 0x3C));
            const volatile uint32_t* src = reinterpret_cast<const volatile uint32_t*>(data + 0x20);
            for (uint32_t k = bytes >> 2; k != 0; --k) *dst++ = *src++;                              // rep movsd
            volatile uint8_t* d1 = reinterpret_cast<volatile uint8_t*>(dst);
            const volatile uint8_t* s1 = reinterpret_cast<const volatile uint8_t*>(src);
            for (uint32_t k = bytes & 3u; k != 0; --k) *d1++ = *s1++;                                // rep movsb (count 0)
        }
        float minv[3] = {0.0f, 0.0f, 0.0f}, maxv[3] = {0.0f, 0.0f, 0.0f}, cur[3];
        bool first = true;
        if (rd<uint32_t>(self, 0x40) != 0u) {
            const uint32_t arr = rd<uint32_t>(self, 0x3C);
            uint32_t p1 = arr + 0x10u, vecArr = arr + 0x1Cu, flagPtr = arr + 2u;
            uint32_t idx = 0u;
            for (;;) {
                if (static_cast<int8_t>(rd<uint8_t>(P(flagPtr), 0)) >= 0) {
                    uint32_t corner = vecArr;
                    for (int c = 0; c < 8; ++c) {
                        Cgr_Add(cur, static_cast<const float*>(P(p1)), static_cast<const float*>(P(corner)));
                        if (first) {
                            first = false;
                            std::memcpy(minv, cur, 12);
                            std::memcpy(maxv, cur, 12);
                        } else {
                            Cgr_VecFn(h2::resolveCall(0x005C2610), A(minv), A(cur));
                            Cgr_VecFn(h2::resolveCall(0x005C25D0), A(maxv), A(cur));
                        }
                        corner += 0xCu;
                    }
                }
                p1 += 0x7Cu;
                flagPtr += 0x7Cu;
                vecArr += 0x7Cu;
                ++idx;
                if (idx == rd<uint32_t>(self, 0x40)) break;
            }
        }
        float* const ext = reinterpret_cast<float*>(static_cast<uint8_t*>(self) + 0x18);
        Cgr_Sub(ext, maxv, minv);
        h2::callThis<uint32_t>(0x005C1EF0, ext, 0x3F000000u);
        Cgr_Sub(reinterpret_cast<float*>(static_cast<uint8_t*>(self) + 0x24), maxv, ext);
    }
    uint32_t arr2 = rd<uint32_t>(self, 0x3C);
    if (arr2 == 0u) {
        const uint32_t p = Cgr_CallC1(h2::resolveCall(0x004DFA10), 0u, 0x7Cu);
        wr<uint32_t>(self, 0x3C, p);
        volatile uint32_t* z = static_cast<volatile uint32_t*>(P(p));
        for (uint32_t k = 31u; k != 0; --k) *z++ = 0u;                                               // rep stosd
        arr2 = rd<uint32_t>(self, 0x3C);
        const uint32_t PV = 0x42C80000u, NV = 0xC2C80000u;
        wr<uint32_t>(self, 0x18, PV);
        wr<uint32_t>(self, 0x1C, PV);
        wr<uint32_t>(self, 0x20, PV);
        wr<uint32_t>(self, 0x40, 1u);
        void* const rec = P(arr2);
        wr<uint16_t>(rec, 0x00, 1u);
        static const uint32_t kv[24] = {PV, PV, PV, PV, NV, PV, NV, NV, PV, NV, PV, PV, PV, PV, NV, PV, NV, NV, NV, NV, NV, NV, PV, NV};
        for (int i = 0; i < 24; ++i) wr<uint32_t>(rec, 0x1C + 4 * i, kv[i]);
        wr<uint32_t>(self, 0x30, PV);
        wr<uint32_t>(self, 0x34, PV);
        wr<uint32_t>(self, 0x38, PV);
    }
    return Cgr_CallE0(h2::resolveCall(0x005BF900), st, arr2);
}

} // namespace h2::impl
