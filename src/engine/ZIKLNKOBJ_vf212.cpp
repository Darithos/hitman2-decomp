// ZIKLNKOBJ vtable slot 212 -- 0x004711A0 -- build a rotation matrix from the direction (a - this.vf034()) and hand it to this.vf211(matrix, position).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf212(ZIKLNKOBJ* this, const float* a);       // RET 4; EAX = the vf211 result (the last call), see below
//
// vec = {0,0,0};  this.vf034(vec);                                     // slot 0x88/4: fills the object's position into vec (its result is ignored)
// out[0] = a[0] - vec[0];  out[1] = a[1] - vec[1];  out[2] = a[2] - vec[2];      // x87: fld [a] ; fsub [vec] per lane (loaded as extended, stored as float; `a` is read AFTER the vf034 call)
// out[1] = 0;                                                           // `mov dword [esp+0x20],0` after the three fstp
// 0x005C1F10(out)                                                       // __thiscall, no stack args: negates the three floats in place (fld/fchs/fstp)
// 0x005C4090(mat, &out, 0)                                              // the callee takes its vector in EDX and `this` = mat in ECX plus ONE stack arg (RET 4): __fastcall(mat, &out, 0)
//                                                                       //   it writes a 3x3 matrix (36 bytes) into mat
// return this.vf211(mat, vec);                                         // slot 0x34C/4; EAX = its result
//
// FRAME (R2): the original reserves `sub esp,0x44` below its two pushes: 8 bytes of register spills, vec at +0x08 (12), out at +0x14 (12), mat at +0x20 (36 bytes, up to the return
// address). The callees get the addresses of vec and mat and may write up to the end of that frame (a 36-byte matrix copy into a 12-byte buffer smashed the stack cookie of another
// function once), so the locals are laid out in ONE 0x44-byte struct with the same offsets.
//
// x87: the three `fld/fsub` pairs run in an __asm block on the live FPU, exactly like the original (precision control, signalling NaNs, denormals and the order of the operands
// are all the original's), then the stores. The matrix and position are passed on, nothing is returned in ST0.
//
// EAX AT THE RET: the result of the slot-211 call. In ZIKLNKOBJ's hierarchy (ZIKLNKOBJ, ZCTRLIKLNKOBJ, ZLNKWHANDS = 0x0047F460; ZPlayer, ZHITMAN2 = 0x0045EBE0; ZActor, ZTRACKLNKHM2 =
// 0x004653B0; data/vtables_raw.json) every target overwrites EAX before any path can return (0x0047F460: `mov eax,[ecx]` as its first instruction; 0x0045EBE0: `mov eax,[esp+0x14]`
// before its final call; 0x004653B0: `mov eax,[esi]` before its first call; read in the asm, and tools/audit_callee_eax.py reports all three as not leaky), so the original's entry
// EAX (&vec) never reaches the result and a plain vcall is exact. Verified in the function lab (tests/lab/ZIKLNKOBJ_vf212.cpp). Not hooked into the game.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
struct ZIKLNKOBJ_vf212_Frame {          // the original's 0x44-byte local area (offsets from its first local)
    uint8_t spill[8];                   // +0x00  the original keeps &vec / &out here
    float   vec[3];                     // +0x08
    float   out[3];                     // +0x14
    uint8_t mat[36];                    // +0x20  3x3 matrix written by 0x005C4090
};
static_assert(sizeof(ZIKLNKOBJ_vf212_Frame) == 0x44, "frame must have the original's size");
static_assert(offsetof(ZIKLNKOBJ_vf212_Frame, mat) == 0x20, "mat offset");
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf212(void* self, void* /*edx*/, const float* a) {
    ZIKLNKOBJ_vf212_Frame f;
    f.vec[0] = 0.0f;
    f.vec[1] = 0.0f;
    f.vec[2] = 0.0f;
    h2::vcall<uint32_t>(self, 34, static_cast<float*>(f.vec));                       // result ignored: EAX is rewritten right after
    const float* const pa = a;                                                       // `a` is dereferenced after the call, as in the original
    const float* const pv = f.vec;
    float* const po = f.out;
    __asm {
        mov   edx, pa
        mov   eax, pv
        mov   ecx, po
        fld   dword ptr [edx]
        fsub  dword ptr [eax]
        fld   dword ptr [edx + 4]
        fsub  dword ptr [eax + 4]
        fld   dword ptr [edx + 8]
        fsub  dword ptr [eax + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
    wr<uint32_t>(f.out, 4, 0u);
    h2::callThis<void>(0x005C1F10, f.out);
    reinterpret_cast<void(__fastcall*)(void*, void*, uint32_t)>(h2::resolveCall(0x005C4090))(f.mat, f.out, 0u);     // this = mat (ECX), vector = EDX, one stack arg
    return h2::vcall<uint32_t>(self, 211, static_cast<void*>(f.mat), static_cast<float*>(f.vec));
}

} // namespace h2::impl
