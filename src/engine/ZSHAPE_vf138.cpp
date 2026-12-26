// ZSHAPE vtable slot 138 -- 0x00451BC0 -- (x87) evaluate a cubic Bezier-like blend of a 4-point control array at parameter t and ADD it into the out vector.
//
//   uint32_t __thiscall ZSHAPE_vf138(ZSHAPE* this, float* out /*vec3*/, float t);        // RET 8
//
// P = this.vf132(t, &t);              // slot 132 (0x210): __thiscall, 2 stack args (t, pointer to the caller's own copy of t, which it may overwrite); returns a pointer to 12 dwords (4 vec3 control points)
// s = t (re-read from its slot after the call);  s2 = s*s;  c1 = 1.0f - s;  c2 = c1*c1;  c3 = c2*c1
// out = (0,0,0)
// out += 0x005C1ED0(P[0..2],  c3)                    // __fastcall-like (ECX = dest tmp, EDX = source vec3), RET 4: tmp = src * arg
// out += 0x005C1ED0(P[3..5],  c2*s * 3.0f [0x0063B87C])
// out += 0x005C1ED0(P[6..8],  c1*s2 * 3.0f)
// out += 0x005C1ED0(P[9..11], s2*s)
// EAX at the RET: the LEA EAX,[ESP+0x14] of the third segment = the address of the original's dead stack temporary (3 floats); it is not a meaningful value (the lab cannot compare it (stack addresses) /
//   mask 0). The 4th call's EAX (0x5C1ED0 is FPU-only and leaves EAX alone) is never loaded into EAX again. Mine returns the address of my own temporary.
// Frame (the original: sub esp,0x54): +0 c1, +4 c2, +8 s2, +0xC s, +0x14 tmp (3 floats), +0x20 copy of the 12 control dwords, +0x50 unused (-1.0f).
// x87: every segment is an __asm block in the original's instruction order (FST/FSTP rounding to float): FNLAB_PC = 24 / 53 / 64.
// Verified in the function lab (tests/lab/ZSHAPE_vf138.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
typedef uint32_t(__fastcall* Fast138Fn)(void* ecxv, const void* edxv, uint32_t arg);
inline uint32_t ptrBits138(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void addVec138(uint32_t* dst, const uint32_t* src) {   // dst += src with the original's FLD/FADD/FXCH/FSTP order
    __asm {
        mov   ecx, dst
        mov   edx, src
        fld   dword ptr [ecx]
        fadd  dword ptr [edx]
        fld   dword ptr [ecx + 4]
        fadd  dword ptr [edx + 4]
        fld   dword ptr [ecx + 8]
        fadd  dword ptr [edx + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
}
} // namespace

uint32_t __fastcall ZSHAPE_vf138(void* self, void* /*edx*/, uint32_t* out, uint32_t t) {
    volatile uint32_t L[0x54 / 4];                                  // the original's frame; L[0]=c1 L[1]=c2 L[2]=s2 L[3]=s L[5..7]=tmp L[8..19]=control copy
    volatile uint32_t* const pL = L;
    uint32_t* const tmp = const_cast<uint32_t*>(&L[5]);
    uint32_t* const ctl = const_cast<uint32_t*>(&L[8]);
    uint32_t slot = t;                                     // the caller's argument slot of t, passed by address to vf132
    const uint32_t P = h2::vcall<uint32_t>(self, 132, t, ptrBits138(&slot));
    const uint32_t* const src = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(P));
    const uint32_t* const pslot = &slot;
    uint32_t arg;
    __asm {
        mov   ecx, pslot
        mov   edx, pL
        fld   dword ptr [ecx]
        fmul  dword ptr [ecx]
        fstp  dword ptr [edx + 8]
        fld   dword ptr ds:[0x0063B7E8]
        fsub  dword ptr [ecx]
        fst   dword ptr [edx]
    }
    for (int i = 0; i < 12; ++i) ctl[i] = src[i];          // 12 dwords copied from the result of vf132 (the x87 stack still holds c1)
    L[3] = slot;
    out[0] = 0; out[1] = 0; out[2] = 0;
    __asm {
        mov   edx, pL
        fmul  dword ptr [edx]
        fst   dword ptr [edx + 4]
        fmul  dword ptr [edx]
        fstp  dword ptr [arg]
    }
    Fast138Fn f = reinterpret_cast<Fast138Fn>(h2::resolveCall(0x005C1ED0));
    f(tmp, &ctl[0], arg);
    addVec138(out, tmp);
    __asm {
        mov   edx, pL
        fld   dword ptr [edx + 4]
        fmul  dword ptr [edx + 0xC]
        fmul  dword ptr ds:[0x0063B87C]
        fstp  dword ptr [arg]
    }
    f = reinterpret_cast<Fast138Fn>(h2::resolveCall(0x005C1ED0));
    f(tmp, &ctl[3], arg);
    addVec138(out, tmp);
    __asm {
        mov   edx, pL
        fld   dword ptr [edx]
        fmul  dword ptr [edx + 8]
        fmul  dword ptr ds:[0x0063B87C]
        fstp  dword ptr [arg]
    }
    f = reinterpret_cast<Fast138Fn>(h2::resolveCall(0x005C1ED0));
    f(tmp, &ctl[6], arg);
    addVec138(out, tmp);
    __asm {
        mov   edx, pL
        fld   dword ptr [edx + 8]
        fmul  dword ptr [edx + 0xC]
        fstp  dword ptr [arg]
    }
    f = reinterpret_cast<Fast138Fn>(h2::resolveCall(0x005C1ED0));
    f(tmp, &ctl[9], arg);
    addVec138(out, tmp);
    const uint32_t ret = ptrBits138(tmp);
    return ret;
}

} // namespace h2::impl
