// ConstrainedParticleSystem::FindFaces -- 0x004E1270 -- build the bounding box of the particles, query the collision object for faces inside it and test every found face
// (a box-vs-box test of two vectors computed per face): sets [this+0xE] when a face fits.
//
//   uint32_t __thiscall FindFaces(ConstrainedParticleSystem* this);        // plain RET; declared `void` by Ghidra but EAX is live, see below
//   fields (packed, odd offsets): [0x08] / [0x09] / [0x0E] bytes, [0x0A] -> face-list object (virtual iterator), [0x0F] -> particle array (stride 0x34: two vec3 at +0 and +0xC),
//                                 [0x28] signed particle count, [0x5D] -> the face-query object (created on demand)
//
//   min = (1e7, 1e7, 1e7)  [0x4B189680],  max = (-1e7, -1e7, -1e7)  [0xCB189680];                    // local frame, offsets below
//   p = [0x0F] (read BEFORE the count test; kept in a register)
//   for (i = 0; i < [0x28] (re-read after every iteration, signed); ++i, p += 0x34) {
//        fast(0x005C2610, &min, p + 0xC);  fast(0x005C25D0, &max, p + 0xC);  fast(0x005C2610, &min, p);  fast(0x005C25D0, &max, p);   // __fastcall(ECX = &bound, EDX = &vec3), plain RET:
//   }                                                                                         //   min.k = vec.k if min.k > vec.k;  max.k = vec.k if max.k < vec.k  (the original's own helpers)
//   min.k -= 15.0f (float at 0x0063FED4);  max.k += 15.0f;                                      // FLD / FSUB m32 / FSTP, per component
//   center = min + max;  0x005C1EF0(&center, 0.5f);  half = max - min;  0x005C1EF0(&half, 0.5f);   // vec3 ops (FLD/FADD/FSUB m32 then FSTP); the scale is __thiscall, RET 4, arg = float bits 0x3F000000
//   G = 36-byte local object: 0x005C2BE0(&G) [__thiscall, RET 0]
//   if ([0x5D] == 0) {                                                                         // create the query object
//        0x005C2BE0(&G);  q = cdecl 0x004DFA10(0x93);
//        h = q ? callThis(0x005CB7F0, q, [[g+0x98]+0xAD8], 10.0f (0x41200000), 0x20, 0) : 0;   // RET 16 (the engine pointer and the field are read only if q != 0)
//        [0x5D] = h;  byte [h+0x6E] = 1;  byte [[0x5D]+0x6F] = 1;  flag = 1                      // h == 0 faults in the original (NULL + 0x6E); the null case is traced on the ORIGINAL alone
//   } else { 0x005C2BE0(&G); flag = 0; }
//   r = callThis(0x005CB8B0, [0x5D] (re-read), &center, &G, &half, flag);                       // RET 16, fills G; its result is the function's EAX if [0x0A] == 0
//   L = [0x0A];  if (L == 0) return r;                                                          // EAX = the 0x005CB8B0 result
//   byte [0x09] = byte [0x08];  byte [0x0E] = 0;  byte [0x08] = 0;
//   L.vf18(&I);                                                                                  // virtual slot 18 (+0x48), RET 4: begin iteration, I = 3 dwords
//   item = [0x0A].vf20(&I);   [0x0A] RE-READ; slot 20 (+0x50), RET 4: next, EAX = item
//   if (I[0] == 0) return item;
//   do {
//        P = callThis(0x00424320, [[g]+0x98], item);                                              // pointer lookup (RET 4); P is used unchecked
//        callThis(0x005BCC50, P, &W0);  callThis(0x005BD700, P, &W0);  callThis(0x005BCC30, P, &W1);   // RET 4 each: W0, W1 = vec3
//        W2 = W0 - W1;  W3 = W0 + W1;                                                              // FLD/FSUB|FADD m32, FSTP
//        for k in 0..2:  ok[k] = (W2[k] <= max[k]) && (W3[k] >= min[k]);                           // FCOMP + `test ah,0x41; jp` / `test ah,1; jnz`: false for NaN
//        if (ok[0] && ok[1] && ok[2]) { byte [0x0E] = 1;  return 1; }                              // EAX = 1
//        item = [0x0A].vf20(&I);                                                                   // `[0x0A]` re-read each time
//   } while (I[0] != 0);                                                                           // loop test on the LOCAL I[0]; exit with EAX = the last slot-20 result
//   return item;
//
// EAX AT THE RET: three origins: the 0x005CB8B0 result (no face list), the slot-20 result `item` (list exhausted), or 1 (a face fits: `mov eax,1` of the last flag, then `mov al,[flag2]`).
// Callee-EAX: 0x005CB8B0 and the slot 20 targets (0x0043BD10 / 0x005AE2D0) write EAX in full (tools/audit_callee_eax.py: leaky=False); 0x005C2610 / 0x005C25D0 / 0x005C1EF0 are leaky but their
// results are dead here.
// R2 (frame): the original reserves `sub esp,0xAC` bytes. The locals the game gets pointers to keep THEIR OFFSETS in one 0xAC-byte struct: min R4, max R0x10, half R0x24, center R0x30, I R0x3C,
// W0 R0x4C, W1 R0x58, W2 R0x68, W3 R0x78, G R0x88 (36 bytes to the end of the frame). The original's other slots are compiler spills of pointers to those objects (kept as padding).
// Not reproduced: the MSVC exception frame (push -1 / handler 0x0063269B / fs:[0], the state byte). The null-allocation path (h == 0) stores through NULL like the original (it is not run in the lab).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read at every engine use, used unchecked; engine +0x98, then +0xAD8 on creation).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_FindFaces.cpp), run at FNLAB_PC=24 / 53 / 64 too.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline const void* engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }

// the original's local frame (0xAC bytes), offsets from the lowest local
struct FindFacesFrame {
    uint32_t spill0;            // 0x00
    float    min[3];            // 0x04
    float    max[3];            // 0x10
    uint32_t spill1[2];         // 0x1C
    float    half[3];           // 0x24
    float    center[3];         // 0x30
    uint32_t I[3];              // 0x3C
    uint32_t spill2;            // 0x48
    float    W0[3];             // 0x4C
    float    W1[3];             // 0x58
    uint32_t spill3;            // 0x64
    float    W2[3];             // 0x68
    uint32_t spill4;            // 0x74
    float    W3[3];             // 0x78
    uint32_t spill5;            // 0x84
    uint32_t G[9];              // 0x88 .. 0xAC
};
static_assert(sizeof(FindFacesFrame) == 0xAC, "frame must be the original's 0xAC bytes");
static_assert(offsetof(FindFacesFrame, G) == 0x88, "G at 0x88");

// __fastcall(ECX, EDX) original helper with a plain RET (inline vec3 min/max update)
inline void fast(uintptr_t addr, const void* ecx, const void* edx) {
    reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(addr))(ecx, edx);
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_FindFaces(void* self, void* /*edx*/) {
    FindFacesFrame f;
    int32_t n = rd<int32_t>(self, 0x28);
    uint32_t p = rd<uint32_t>(self, 0x0F);
    {
        const uint32_t hi = 0x4B189680u, lo = 0xCB189680u;
        memcpy(&f.min[0], &hi, 4); memcpy(&f.min[1], &hi, 4); memcpy(&f.min[2], &hi, 4);
        memcpy(&f.max[0], &lo, 4); memcpy(&f.max[1], &lo, 4); memcpy(&f.max[2], &lo, 4);
    }
    if (n > 0) {
        uint32_t q = p + 0xC;
        int32_t i = 0;
        do {
            fast(0x005C2610, f.min, P(q));
            fast(0x005C25D0, f.max, P(q));
            fast(0x005C2610, f.min, P(p));
            fast(0x005C25D0, f.max, P(p));
            n = rd<int32_t>(self, 0x28);
            p += 0x34;
            q += 0x34;
            ++i;
        } while (i < n);
    }
    f.min[0] = f.min[0] - h2::g<float>(0x0063FED4);
    f.min[1] = f.min[1] - h2::g<float>(0x0063FED4);
    f.min[2] = f.min[2] - h2::g<float>(0x0063FED4);
    f.max[0] = f.max[0] + h2::g<float>(0x0063FED4);
    f.max[1] = f.max[1] + h2::g<float>(0x0063FED4);
    f.max[2] = f.max[2] + h2::g<float>(0x0063FED4);
    {
        const float x = f.min[0] + f.max[0], y = f.min[1] + f.max[1], z = f.min[2] + f.max[2];
        f.center[0] = x; f.center[1] = y; f.center[2] = z;
    }
    h2::callThis<uint32_t>(0x005C1EF0, f.center, 0x3F000000u);
    {
        const float x = f.max[0] - f.min[0], y = f.max[1] - f.min[1], z = f.max[2] - f.min[2];
        f.half[0] = x; f.half[1] = y; f.half[2] = z;
    }
    h2::callThis<uint32_t>(0x005C1EF0, f.half, 0x3F000000u);
    uint32_t flag;
    if (rd<uint32_t>(self, 0x5D) == 0u) {
        h2::callThis<uint32_t>(0x005C2BE0, f.G);
        const uint32_t q = h2::callCdecl<uint32_t>(0x004DFA10, 0x93u);
        uint32_t h = 0u;
        if (q != 0u) {
            const uint32_t field = rd<uint32_t>(engine(), 0xAD8);
            h = h2::callThis<uint32_t>(0x005CB7F0, P(q), field, 0x41200000u, 0x20u, 0u);
        }
        wr<uint32_t>(self, 0x5D, h);
        wr<uint8_t>(const_cast<void*>(P(h)), 0x6E, 1u);                 // h == 0: store through NULL + 0x6E, like the original
        wr<uint8_t>(const_cast<void*>(P(rd<uint32_t>(self, 0x5D))), 0x6F, 1u);
        flag = 1u;
    } else {
        h2::callThis<uint32_t>(0x005C2BE0, f.G);
        flag = 0u;
    }
    const uint32_t r = h2::callThis<uint32_t>(0x005CB8B0, P(rd<uint32_t>(self, 0x5D)), A(f.center), A(f.G), A(f.half), flag);
    const void* list = P(rd<uint32_t>(self, 0x0A));
    if (list == nullptr) return r;
    wr<uint8_t>(self, 0x09, rd<uint8_t>(self, 0x08));
    wr<uint8_t>(self, 0x0E, 0u);
    wr<uint8_t>(self, 0x08, 0u);
    h2::vcall<uint32_t>(list, 18, A(f.I));
    uint32_t item = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x0A)), 20, A(f.I));
    if (f.I[0] == 0u) return item;
    do {
        const uint32_t obj = h2::callThis<uint32_t>(0x00424320, engine(), item);
        h2::callThis<uint32_t>(0x005BCC50, P(obj), A(f.W0));
        h2::callThis<uint32_t>(0x005BD700, P(obj), A(f.W0));
        h2::callThis<uint32_t>(0x005BCC30, P(obj), A(f.W1));
        {
            const float x = f.W0[0] - f.W1[0], y = f.W0[1] - f.W1[1], z = f.W0[2] - f.W1[2];
            f.W2[0] = x; f.W2[1] = y; f.W2[2] = z;
        }
        {
            const float x = f.W0[0] + f.W1[0], y = f.W0[1] + f.W1[1], z = f.W0[2] + f.W1[2];
            f.W3[0] = x; f.W3[1] = y; f.W3[2] = z;
        }
        bool ok[3];
        for (int k = 0; k < 3; ++k) ok[k] = (f.W2[k] <= f.max[k]) && (f.W3[k] >= f.min[k]);
        if (ok[0] && ok[1] && ok[2]) {
            wr<uint8_t>(self, 0x0E, 1u);
            return 1u;
        }
        item = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x0A)), 20, A(f.I));
    } while (f.I[0] != 0u);
    return item;
}

} // namespace h2::impl
