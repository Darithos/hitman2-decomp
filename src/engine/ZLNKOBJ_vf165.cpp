// ZLNKOBJ vtable slot 165 -- 0x0047CDD0 -- find the index (starting at 2) of the entry whose local-space box contains `point`, else the one whose transformed point is closest.
//
//   uint32_t __thiscall ZLNKOBJ_vf165(ZLNKOBJ* this, const float* point);                // RET 4; EAX = the best index (0 if nothing qualified)
//
// A = callThis(0x0047CF90, this);  B = this.vf170();                                     // two 48-byte-per-entry tables (A: transforms, B: boxes)
// best = 0 (index), bestVal = 1e38f (raw 0x7E967699);
// for (i = 2; i != this->0x20; ++i) {                                                    // != : the original loops until the count is hit exactly
//   P0 = B[i].0x00 (3 floats);  P1 = B[i].0x10 (3 floats);                               // 0x0045B1D0 (fastcall: ecx = dst, edx = src) copies 12 bytes
//   out = f(P0, A[i]);  out += A[i].0x24;  v = point - out;  v = g(v, A[i]);            // 0x0047CFA0 / 0x0047D020 / 0x0047D060 / 0x0047CF20 (all fastcall, 12-byte outputs)
//   if (|v.x| < P1.x && |v.y| < P1.y && |v.z| < P1.z) { bestVal = 0.0f; best = i; }      // |.| = 0x0047D0A0 (stdcall, float in ST0); strict ordered "<" (NaN fails)
//   d = (float)length(v);                                                              // 0x0044FDA0 (thiscall, result in ST0), ROUNDED TO FLOAT on the store
//   if (bestVal >= d) { bestVal = d; best = i; }                                       // FCOMP + `test ah,1`: skip when best < d or unordered
// }
// return best;
//
// The locals are the original's 52-byte frame block in the same order and the same contiguous layout (out[3] P1[3] P0[3] d v[3]), as raw 32-bit words so that a NaN payload is
// never altered by an FPU load/store. The float results are compared as floats (x87 compares, NaN never selects). Verified in tests/lab/ZLNKOBJ_vf165.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
template <class R, class... A> inline R callFastcall(uintptr_t addr, A... args) {          // original __fastcall: first two arguments in ECX / EDX, the rest on the stack
    return reinterpret_cast<R(__fastcall*)(A...)>(h2::resolveCall(addr))(args...);
}
inline float bitsToFloat(uint32_t b) { float f; std::memcpy(&f, &b, sizeof f); return f; }
} // namespace

uint32_t __fastcall ZLNKOBJ_vf165(void* self, void* /*edx*/, const void* point) {
    uint32_t f[13];                                                  // [ebp-0x48 .. ebp-0x14): out(3) P1(3) P0(3) d(1) v(3), contiguous like the original
    uint32_t* const out = f;
    uint32_t* const p1 = f + 3;
    uint32_t* const p0 = f + 6;
    uint32_t* const dd = f + 9;
    uint32_t* const v = f + 10;
    const uint32_t a = h2::callThis<uint32_t>(0x0047CF90, self);
    const uint32_t b = h2::vcall<uint32_t>(self, 170);
    uint32_t bestIdx = 0;
    uint32_t bestBits = 0x7E967699u;
    for (int32_t i = 2; i != rd<int32_t>(self, 0x20); ++i) {
        const uint32_t off = static_cast<uint32_t>(i) * 0x30u;
        callFastcall<void>(0x0045B1D0, p0, reinterpret_cast<const void*>(static_cast<uintptr_t>(b + off)));
        callFastcall<void>(0x0045B1D0, p1, reinterpret_cast<const void*>(static_cast<uintptr_t>(b + off + 0x10)));
        callFastcall<void>(0x0047CFA0, out, p0, reinterpret_cast<const void*>(static_cast<uintptr_t>(a + off)));
        callFastcall<void>(0x0047D020, out, reinterpret_cast<const void*>(static_cast<uintptr_t>(a + off + 0x24)));
        callFastcall<void>(0x0047D060, v, point, out);
        callFastcall<void>(0x0047CF20, v, reinterpret_cast<const void*>(static_cast<uintptr_t>(a + off)));
        if (h2::callStd<float>(0x0047D0A0, v[0]) < bitsToFloat(p1[0])) {
            if (h2::callStd<float>(0x0047D0A0, v[1]) < bitsToFloat(p1[1])) {
                if (h2::callStd<float>(0x0047D0A0, v[2]) < bitsToFloat(p1[2])) {
                    bestBits = 0u;
                    bestIdx = static_cast<uint32_t>(i);
                }
            }
        }
        const float d = static_cast<float>(h2::callThis<double>(0x0044FDA0, v));       // FSTP float [d]: the callee's ST0 is rounded to a float here
        std::memcpy(dd, &d, sizeof d);
        if (bitsToFloat(bestBits) >= bitsToFloat(dd[0])) {                              // FLD best ; FCOMP d ; test ah,1 ; jnz skip
            bestBits = dd[0];
            bestIdx = static_cast<uint32_t>(i);
        }
    }
    return bestIdx;
}

} // namespace h2::impl
