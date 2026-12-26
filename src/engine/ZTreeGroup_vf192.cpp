// ZTreeGroup vtable slot 192 -- 0x00456BF0 -- compute an axis-aligned box (min = A - B, max = B + A) from the oriented extents of `obj` and hand it to 0x005C8150 together with obj->+0x64.
//
//   uint32_t __thiscall ZTreeGroup_vf192(ZTreeGroup* this, ZGEOM* obj);                    // RET 4; EAX = the 0x005C8150 result (0 when obj->+0x64 == 0)
//
// if (obj->+0x64 == 0) return 0;                                  // EAX = the zero that was tested
// ebx = this.vf190();                                             // object whose method 0x005C8150 is called last
// local frame (0x54 bytes in the original, ONE block; the callees below write into it): A (vec3), B (vec3), max (vec3), min (vec3), mat (36 bytes = 3x3 matrix)
// callThis(0x005C2BE0, &mat);                                     // matrix constructor
// callThis(0x005BCC50, obj, &A);  callThis(0x005BCED0, obj, &mat, &A);  callThis(0x005BCC30, obj, &B);
// this.vf38(&mat, &A);                                            // slot 0x98 / 4
// fastcall(0x005C5FC0)(ECX = &mat, EDX = &B);                     // custom convention: no stack arguments, ECX / EDX only, plain RET
// min = A - B;  max = B + A;                                      // component-wise, x87 float adds/subs (FLD/FSUB/FADD/FSTP, each stored as float)
// return callThis(0x005C8150, ebx, obj->+0x64 /* re-read here */, &min, &max);   // the last call: its EAX
// Verified in the function lab (tests/lab/ZTreeGroup_vf192.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf192(void* self, void* /*edx*/, void* obj) {
    if (rd<uint32_t>(obj, 0x64) == 0) return 0;
    const uint32_t owner = h2::vcall<uint32_t>(self, 190);
    // The original keeps all of these in one 0x54-byte frame (offsets from the frame start): A +0x00, B +0x0C, max +0x18, min +0x24, matrix +0x30 (36 bytes, up to the end).
    uint8_t frame[0x54];
    uint8_t* const vecA = frame + 0x00;
    uint8_t* const vecB = frame + 0x0C;
    uint8_t* const vmax = frame + 0x18;
    uint8_t* const vmin = frame + 0x24;
    uint8_t* const mat  = frame + 0x30;
    h2::callThis<uint32_t>(0x005C2BE0, mat);
    h2::callThis<uint32_t>(0x005BCC50, obj, vecA);
    h2::callThis<uint32_t>(0x005BCED0, obj, mat, vecA);
    h2::callThis<uint32_t>(0x005BCC30, obj, vecB);
    h2::vcall<uint32_t>(self, 38, mat, vecA);
    typedef uint32_t(__fastcall * Fn5C5FC0)(void* mat, void* vec);
    reinterpret_cast<Fn5C5FC0>(h2::resolveCall(0x005C5FC0))(mat, vecB);
    // A and B are read AFTER the calls above (they may have rewritten them)
    wr<float>(vmin, 0, rd<float>(vecA, 0) - rd<float>(vecB, 0));
    wr<float>(vmin, 4, rd<float>(vecA, 4) - rd<float>(vecB, 4));
    wr<float>(vmin, 8, rd<float>(vecA, 8) - rd<float>(vecB, 8));
    wr<float>(vmax, 0, rd<float>(vecB, 0) + rd<float>(vecA, 0));
    wr<float>(vmax, 4, rd<float>(vecB, 4) + rd<float>(vecA, 4));
    wr<float>(vmax, 8, rd<float>(vecB, 8) + rd<float>(vecA, 8));
    const uint32_t key = rd<uint32_t>(obj, 0x64);
    return h2::callThis<uint32_t>(0x005C8150, reinterpret_cast<void*>(static_cast<uintptr_t>(owner)), key, vmin, vmax);
}

} // namespace h2::impl
