// ZCoverBlock vtable slot 83 -- 0x0050F3A0 -- refresh the cover block's cached transform and classify it by probing the world with two short line traces (a state value written to this+0x18).
//
//   uint32_t __thiscall ZCoverBlock_vf083(ZCoverBlock* this);        // plain RET (no stack argument); EAX = see below (the old/new this+0x18, or a mix of a callee's EAX and an x87 status word)
//
// frame (`sub esp,0xDC`; offsets from the frame base L): E = +0x00 (vec3), B = +0x0C (vec3), D = +0x18 (vec3), C = +0x24 (3x3 matrix, 36 bytes), G = +0x48 (a 0x70-byte ray/trace record: pos +0x00,
// direction F = +0x0C, float +0x34, dword +0x44, byte +0x6C), A = +0xB8 (3x3 matrix, 36 bytes, ends at the frame top). G's other bytes are never initialised by this function.
// this->vf33(&A, this+0x25);                       // [eax+0x84], thiscall RET 8: (matrix out, vec3 out); called with ARGS (A first, this+0x25 second)
// [this+0x31] = A.x; [this+0x35] = A.y; [this+0x39] = A.z;
// if ((v = [this+0x18]) != 0) return v;            // EAX = that dword
// 0x005C5CC0(this = &G)                            // sets [G+0x34] = 1.0f, [G+0x44] = 0, byte [G+0x6C] = 1
// this->vf33(&C, &B);
// D = (C[6], C[7], C[8])  (stores in the order D.y, D.x, D.z);   0x005C1EF0(&D, 100.0f)           // __thiscall, RET 4: vec3 *= scalar
// E = (C[0], C[1], C[2])  (E.y, E.x, E.z);   0x005C1F10(&E)                                       // __thiscall plain RET: negate in place
// F = E (re-read after the call: F.y, byte [G+0x6C] = 0, F.x, F.z);   0x005C1EF0(&F, 200.0f)
// G.y = (float)(B.y + 80.0f [0x006480F8])  (x87 FLD/FADD/FSTP);  G.x = B.x;  G.z = B.z                 // raw dword copies for x and z
// C2 = [[[0x006A8C64] + 0x98] + 0xAD8];                                                              // global read ONCE (edx), chain read right before the call
// AL = C2->vf177(&G, 0, 1, -1, 1, 0)               // [edx+0x2C4], thiscall RET 0x18 (six stack arguments), only AL is tested
// if (AL == 0) [this+0x18] = 1;
// (G.y = (float)(B.y + 140.0f [0x00658300])  (x87);  G.x = B.x;  G.z = B.z;  [G+0x34] = 1.0f;  [G+0x44] = 0)   with v = [this+0x18] loaded in the middle of the FP sequence
// if (v != 0) return v;
// (global and chain re-read)  AL = C2->vf177(&G, 0, 1, -1, 1, 0);  if (AL == 0) [this+0x18] = 2;  v = [this+0x18];  if (v != 0) return v;
// f = sysif->vf73(0x0068E3D4, 0x17E)               // [edx+0x124], thiscall RET 8, returns a FLOAT in ST0 (global re-read)
// FCOMP float [0x0063B864] (0.5f); FNSTSW AX; TEST AH,5; JP: not taken only when f < 0.5f (C0 set, C2/C3 clear): [this+0x18] = 3 and return;   otherwise [this+0x18] = 4
//
// EAX AT THE RET: three `jnz` exits leave EAX = the [this+0x18] dword loaded just before (non-zero); the two last exits leave EAX = (the EAX the vf73 call returned with, bits 16..31) | the live x87
// STATUS WORD in AX (`FNSTSW AX`; vf73 is a float getter: its EAX is leftover, the FPU flags are the live ones). That value is produced by a naked helper (ZCoverBlock_vf083_Call73) which loads ECX = sysif, EAX
// = 0 (the value of [this+0x18] the original has in EAX at that call) before the call and executes FCOMP + FNSTSW right after it, returning the whole EAX; the lab runs `fnclex` before both runs.
// Callee-EAX audit: vf33 (single known target for ZCoverBlock's hierarchy: 0x0043D140) and the three direct helpers' results are dead; the AL-tested vf177 receiver is the engine's object at +0xAD8 (class
// unknown, targets of slot 177 in other classes include partial-AL writers whose AL would be the low byte of &G, a stack address: not a path the game takes) -- plain call. sysif->vf73's targets known to
// vtables_raw.json (0x0043E4F0, 0x005AE130) are non-leaky, the singleton's own class is not listed: assumed; the thunk makes its EAX high half visible.
// R2: A, B, C, G are passed to callees by address inside the 0xDC-byte frame (my frame has the same size and offsets); the lab mocks write the whole room behind the pointers (vf33: C and B up to the frame top,
// vf177: G up to the frame top). Uninitialised frame bytes are never read by this function; the mocks log only the bytes the function initialised.
// THE FPU: the B.y + constant sums, the FCOMP/FNSTSW are the original's own instruction sequences in __asm; tested at FNLAB_PC=24, 53 and 64.
// Unchecked by the lab: the real callees (mocked), whether vf33's second argument is really an output (B is read afterwards, so the mock writes it), the singleton class of sysif, the contents of the
// uninitialised parts of G that the real vf177 reads (the original passes garbage there too).
// Verified in the function lab (tests/lab/ZCoverBlock_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// *(float*)dst = (float)(*(float*)src + *(float*)k)   -- fld [src]; fadd [k]; fstp [dst]
void ZCoverBlock_vf083_AddStore(const void* src, void* dst, const void* k) {
    __asm {
        mov  eax, src
        mov  edx, k
        mov  ecx, dst
        fld  dword ptr [eax]
        fadd dword ptr [edx]
        fstp dword ptr [ecx]
    }
}
// sysif->vtable[0x124 / 4](a, b) with ECX = sysif and EAX = eaxIn; the callee returns a float in ST0 and pops 8; then FCOMP float [0x0063B864] and FNSTSW AX like the original.
// Returns EAX: (callee's EAX & 0xFFFF0000) | x87 status word.
__declspec(naked) uint32_t __stdcall ZCoverBlock_vf083_Call73(void* sys, uint32_t eaxIn, const void* a, uint32_t b) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push dword ptr [esp + 16]       // b
        push dword ptr [esp + 16]       // a
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [edx + 0x124]
        fcomp dword ptr ds:[0063B864h]
        fnstsw ax
        ret  16
    }
}
inline bool ZCoverBlock_vf083_Trace(void* c2, void* g) {
    return (reinterpret_cast<uint32_t(__thiscall*)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(
                reinterpret_cast<void**>(rdp(c2, 0))[177])(c2, g, 0u, 1u, 0xFFFFFFFFu, 1u, 0u) & 0xFFu) != 0;
}
} // namespace

uint32_t __fastcall ZCoverBlock_vf083(void* self, void* /*edx*/) {
    alignas(4) uint8_t fr[0xDC];
    uint8_t* const E = fr + 0x00;
    uint8_t* const B = fr + 0x0C;
    uint8_t* const D = fr + 0x18;
    uint8_t* const C = fr + 0x24;
    uint8_t* const G = fr + 0x48;
    uint8_t* const F = fr + 0x54;
    uint8_t* const A = fr + 0xB8;
    uint8_t* const t = static_cast<uint8_t*>(self);

    h2::vcall<uint32_t>(self, 33, static_cast<void*>(A), static_cast<void*>(t + 0x25));
    const uint32_t ax = rd<uint32_t>(A, 0), ay = rd<uint32_t>(A, 4), az = rd<uint32_t>(A, 8);
    wr<uint32_t>(self, 0x31, ax);
    wr<uint32_t>(self, 0x35, ay);
    wr<uint32_t>(self, 0x39, az);
    uint32_t v = rd<uint32_t>(self, 0x18);
    if (v != 0) return v;

    h2::callThis<uint32_t>(0x005C5CC0, G);
    h2::vcall<uint32_t>(self, 33, static_cast<void*>(C), static_cast<void*>(B));
    {
        const uint32_t cy = rd<uint32_t>(C, 0x1C), cx = rd<uint32_t>(C, 0x18), cz = rd<uint32_t>(C, 0x20);
        wr<uint32_t>(D, 4, cy);
        wr<uint32_t>(D, 0, cx);
        wr<uint32_t>(D, 8, cz);
    }
    h2::callThis<uint32_t>(0x005C1EF0, D, 0x42C80000u);
    {
        const uint32_t ey = rd<uint32_t>(C, 4), ex = rd<uint32_t>(C, 0), ez = rd<uint32_t>(C, 8);
        wr<uint32_t>(E, 4, ey);
        wr<uint32_t>(E, 0, ex);
        wr<uint32_t>(E, 8, ez);
    }
    h2::callThis<uint32_t>(0x005C1F10, E);
    {
        const uint32_t ey = rd<uint32_t>(E, 4), ex = rd<uint32_t>(E, 0), ez = rd<uint32_t>(E, 8);
        wr<uint32_t>(F, 4, ey);
        wr<uint8_t>(G, 0x6C, 0u);
        wr<uint32_t>(F, 0, ex);
        wr<uint32_t>(F, 8, ez);
    }
    h2::callThis<uint32_t>(0x005C1EF0, F, 0x43480000u);
    {
        const uint32_t bx = rd<uint32_t>(B, 0), bz = rd<uint32_t>(B, 8);
        ZCoverBlock_vf083_AddStore(B + 4, G + 4, reinterpret_cast<const void*>(0x006480F8));
        wr<uint32_t>(G, 0, bx);
        wr<uint32_t>(G, 8, bz);
    }
    void* const sys1 = h2::gp(0x006A8C64);
    void* const c2a = rdp(rdp(sys1, 0x98), 0xAD8);
    if (!ZCoverBlock_vf083_Trace(c2a, G)) wr<uint32_t>(self, 0x18, 1u);
    {
        const uint32_t bx = rd<uint32_t>(B, 0), bz = rd<uint32_t>(B, 8);
        v = rd<uint32_t>(self, 0x18);
        ZCoverBlock_vf083_AddStore(B + 4, G + 4, reinterpret_cast<const void*>(0x00658300));
        wr<uint32_t>(G, 0, bx);
        wr<uint32_t>(G, 8, bz);
        wr<uint32_t>(G, 0x34, 0x3F800000u);
        wr<uint32_t>(G, 0x44, 0u);
    }
    if (v != 0) return v;
    void* const c2b = rdp(rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    if (!ZCoverBlock_vf083_Trace(c2b, G)) wr<uint32_t>(self, 0x18, 2u);
    v = rd<uint32_t>(self, 0x18);
    if (v != 0) return v;
    const uint32_t r = ZCoverBlock_vf083_Call73(h2::gp(0x006A8C64), 0u, h2::gaddr(0x0068E3D4), 0x17Eu);
    const uint32_t ah = (r >> 8) & 5u;                                       // TEST AH,5; JP taken when the parity of the result byte is even
    const bool jp = (ah == 0u) || (ah == 5u);
    if (!jp) {
        wr<uint32_t>(self, 0x18, 3u);
        return r;
    }
    wr<uint32_t>(self, 0x18, 4u);
    return r;
}

} // namespace h2::impl
