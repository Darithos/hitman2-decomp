// FUN_005b9970 -- 0x005B9970 -- (iozip.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x0041B213 of the verified thunk FUN_0041b210) set the colour at
// this+0x213 from a 32-bit A8R8G8B8 value (stored converted to A1R5G5B5) and return the previous colour converted back to A8R8G8B8.
//
//   uint32_t __thiscall FUN_005b9970(void* this, uint32_t argb);     // RET 4; EAX = 0x005B9B60's result
//
//   A pixel format is { mask[4]; shift[4]; loss[4] } (0x30 bytes): shift = the mask's lowest set bit, loss = 8 - the mask's width. The frame holds a conversion object of two formats
//   (from, to: 0x60 bytes at [esp+0x10] of the original's `sub esp,0x68` frame, R2) that 0x005B9C00 (__stdcall RET 4, ECX ignored: analyses one format in place) and 0x005B9B60
//   (__thiscall RET 8: converts a pixel from -> to) work on.
//   old = [this+0x213];
//   from = analyse({0xFF0000, 0xFF00, 0xFF, 0xFF000000}); to = analyse({0x7C00, 0x3E0, 0x1F, 0x8000});   // inlined twice (the loop of 0x005B9C00)
//   [this+0x213] = sum over the channels of ((argb & from.mask) >> from.shift << from.loss >> to.loss << to.shift);
//   from.mask = {0x7C00, 0x3E0, 0x1F, 0x8000}; 0x005B9C00(&from);                                         // swap the direction: 1555 -> 8888
//   to.mask = {0xFF0000, 0xFF00, 0xFF, 0xFF000000}; 0x005B9C00(&to);
//   return 0x005B9B60(&conv, old, 0);
//
// The masks are immediate constants, so the inlined analysis always takes the same paths: the two `jmp` after the even-mask shift loops (0x005B99D1 and 0x005B9A39) are reached only
// when a non-zero mask shifts down to 0 with its low bit still 0, which cannot happen (cov_waiver +0x61..+0x62 and +0xC9..+0xCA); the loops are written as loops anyway.
// EAX (R1): 0x005B9B60 writes EAX first (`mov eax,ecx`) on every path, so its result needs no preload. Shift counts are masked with 31 (the x86 `shr/shl reg,cl` semantics; all counts
// here are below 32).
// Padding: `mov edi,edi` at 0x005B99AE (2 bytes) and `lea esp,[esp]` at 0x005B99DC (4 bytes), both executed, are not reproduced: pad 005B99AE(2 bytes, skipped),
// pad 005B99DC(4 bytes, skipped).
// Verified in the function lab (tests/lab/FUN_005b9970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
struct FUN_005b9970_Fmt {
    uint32_t mask[4];
    uint32_t shift[4];
    uint32_t loss[4];
};
static_assert(sizeof(FUN_005b9970_Fmt) == 0x30, "pixel format layout");

// the inlined loop (same as 0x005B9C00): per channel, shift = index of the lowest set bit, loss = 8 - number of bits from there to the top set bit
void FUN_005b9970_Analyse(FUN_005b9970_Fmt& f) {
    for (int k = 0; k < 4; ++k) {
        uint32_t m = f.mask[k];
        f.shift[k] = 0;
        f.loss[k] = 8;
        if (m == 0u) continue;
        while ((m & 1u) == 0u) {
            ++f.shift[k];
            m >>= 1;
            if (m == 0u) break;
        }
        if (m == 0u) continue;
        uint32_t loss = 8;
        do {
            m >>= 1;
            --loss;
        } while (m != 0u);
        f.loss[k] = loss;
    }
}

inline uint32_t FUN_005b9970_Chan(uint32_t v, const FUN_005b9970_Fmt& a, const FUN_005b9970_Fmt& b, int k) {
    uint32_t x = v & a.mask[k];
    x >>= (a.shift[k] & 31u);
    x <<= (a.loss[k] & 31u);
    x >>= (b.loss[k] & 31u);
    x <<= (b.shift[k] & 31u);
    return x;
}

void FUN_005b9970_SetMasks(FUN_005b9970_Fmt& f, uint32_t m0, uint32_t m1, uint32_t m2, uint32_t m3) {
    f.mask[0] = m0;
    f.mask[1] = m1;
    f.mask[2] = m2;
    f.mask[3] = m3;
}
} // namespace

uint32_t __fastcall FUN_005b9970(void* self, void* /*edx*/, uint32_t argb) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x213);
    FUN_005b9970_Fmt conv[2];        // { from, to }: the 0x60 bytes the original keeps at [esp+0x10] (handed to 0x005B9B60 as one object)
    FUN_005b9970_SetMasks(conv[0], 0x00FF0000u, 0x0000FF00u, 0x000000FFu, 0xFF000000u);
    FUN_005b9970_Analyse(conv[0]);
    FUN_005b9970_SetMasks(conv[1], 0x7C00u, 0x3E0u, 0x1Fu, 0x8000u);
    FUN_005b9970_Analyse(conv[1]);
    uint32_t px = 0;
    for (int k = 0; k < 4; ++k) px += FUN_005b9970_Chan(argb, conv[0], conv[1], k);
    h2::wr<uint32_t>(self, 0x213, px);
    FUN_005b9970_SetMasks(conv[0], 0x7C00u, 0x3E0u, 0x1Fu, 0x8000u);
    h2::callStd<uint32_t>(0x005B9C00, static_cast<void*>(&conv[0]));
    FUN_005b9970_SetMasks(conv[1], 0x00FF0000u, 0x0000FF00u, 0x000000FFu, 0xFF000000u);
    h2::callStd<uint32_t>(0x005B9C00, static_cast<void*>(&conv[1]));
    return h2::callThis<uint32_t>(0x005B9B60, static_cast<void*>(conv), old, 0u);
}

} // namespace h2::impl
