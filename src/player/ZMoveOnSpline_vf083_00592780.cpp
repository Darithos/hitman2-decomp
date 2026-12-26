// ZMoveOnSpline vtable slot 83 -- 0x00592780 -- (re)initialisation: run the base update 0x0043E670, this.vf62(0x10, 0), then (a direct `jmp 0x005927A0`, Ghidra puts that body
// inside this function: 0x00592780..0x00592922) look up the spline setup: an id from the engine's object at +0xAD8 (vf144("...", 0)), its geom ref stored at this+0xD6, two string
// lookups 0x004206E0 (ids kept in the frame), the geom this+0xDA as a pointer (EBX), the position of the object at this+8 copied into a local vector (0x005BCC30) whose y gets
// +[0x00641A60] and x = z = 0; then for every element of the list object at geom+0x18 call this.vf72(id, idA, &{ref(this), element}) and this.vf72(id, idB, &{ref(this), vector}).
//
//   uint32_t __thiscall ZMoveOnSpline_vf083_00592780(ZMoveOnSpline* this);     // plain RET (no stack arguments)
//
//   0x0043E670(this);  this.vf62(0x10, 0);                        // +0xF8: 2 args (pushed, not cleaned by the caller: RET 8)
//   --- 0x005927A0 (sub esp,0x38: frame F = [esp+0x10] after the 4 register pushes; F+0 idA, F+4 idB, F+8 {ref, elem}, F+0x10 vec{x,y,z}, F+0x1C iter, F+0x28 {ref, x, y, z})
//   eng = [g_pSysInterface]->0x98 (the global is RE-READ before every use, 6 reads)
//   edi = eng->0xAD8 .vf144(&g 0x006864E0, 0);                       // +0x240 on the object at engine+0xAD8, 2 args
//   this->0xD6 = 0x00424310(eng, edi);                               // GeomPtrToRef (RET 4)
//   F+0 = 0x004206E0(eng, &g 0x00688394, 0, &g 0x006963CC, 0x127);    // RET 16
//   F+4 = 0x004206E0(eng, &g 0x00688328, 0, &g 0x006963CC, 0x128);
//   ebx = 0x00424330(eng, this->0xDA);                               // GeomRefToPtr (RET 4)
//   eax = 0x005BCC30(ECX = this->8, &F+0x10);                        // copies 3 dwords (+0x40..+0x48) and returns its argument (RET 4)
//   F+0x14 = (float)(F+0x14 + [0x00641A60]);  F+0x10 = 0; F+0x18 = 0;  // x87: fld / fadd float / fstp (an __asm helper: exact under every precision control)
//   if (!ebx) return eax;
//   ebp = 0x00424310(eng, this);  if (!(l = ebx->0x18)) return ebp;
//   l.vf18(&F+0x1C);  eax = (ebx->0x18).vf20(&F+0x1C);                // +0x48 / +0x50, 1 arg each; ebx->0x18 re-read before every call
//   while (F+0x1C) { F+0xC = eax; F+8 = ebp; this.vf72(edi, F+0, &F+8);  // +0x120, 3 args; the vector is RE-READ from the frame after the call
//                    F+0x30 = F+0x14; F+0x34 = F+0x18; F+0x2C = F+0x10; F+0x28 = ebp; this.vf72(edi, F+4, &F+0x28);
//                    eax = (ebx->0x18).vf20(&F+0x1C); }
//   return eax;
// EAX AT THE RET: (1) ebx == 0: the result of 0x005BCC30 (it writes EAX on its only path: `mov eax,[esp+4]`, i.e. the address F+0x10 of the original's frame); (2) geom->0x18 == 0: the
// result of 0x00424310 (writes EAX on both paths: `mov eax,[esp+4]`, then 0x00428370 / audit_callee_eax: not leaky); (3) the list loop: the result of the LAST vf20 call through
// geom->0x18 (a pointer loaded from game memory: any class; the original's EAX at that call is `lea eax,[esp+0x2c]` = &F+0x1C), so vf20 is called through a naked thunk that preloads
// EAX = &F+0x1C like the original. The frame has the original's 0x38 bytes and offsets (R2): every pointer handed out points into it, mocks may write the rest of it.
// Global read: 0x006A8C64 (pointer, 6 reads); addresses of .data passed: 0x006864E0, 0x00688394, 0x00688328, 0x006963CC.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf083_00592780.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

// ecx = obj ; edx = [ecx] ; eax = arg ; push eax ; call [edx+0x50]       (obj.vf20(arg) with EAX = arg at the call, like `lea eax,[esp+0x2c]; push eax`)
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf083_V20(void* obj, void* arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
// fld dword [p] ; fadd dword [0x00641A60] ; fstp dword [p]
__declspec(naked) void __stdcall ZMoveOnSpline_vf083_AddY(void* p) {
    __asm {
        mov  eax, [esp + 4]
        fld  dword ptr [eax]
        fadd dword ptr ds:[641A60h]
        fstp dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf083_00592780(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043E670, self);
    h2::vcall<uint32_t>(self, 62, 0x10u, 0u);

    // ---- 0x005927A0
    alignas(4) uint8_t F[0x38];
    void* sys = h2::gp(0x006A8C64);
    void* eng = h2::rdp(sys, 0x98);
    void* o = h2::rdp(eng, 0xAD8);
    const uint32_t id = h2::vcall<uint32_t>(o, 144, A32(h2::gaddr(0x006864E0)), 0u);
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng, id);
    h2::wr<uint32_t>(self, 0xD6, ref);
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    const uint32_t ia = h2::callThis<uint32_t>(0x004206E0, eng, A32(h2::gaddr(0x00688394)), 0u, A32(h2::gaddr(0x006963CC)), 0x127u);
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    h2::wr<uint32_t>(F, 0x00, ia);
    const uint32_t ib = h2::callThis<uint32_t>(0x004206E0, eng, A32(h2::gaddr(0x00688328)), 0u, A32(h2::gaddr(0x006963CC)), 0x128u);
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    h2::wr<uint32_t>(F, 0x04, ib);
    const uint32_t da = h2::rd<uint32_t>(self, 0xDA);
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, eng, da);
    void* o8 = h2::rdp(self, 8);
    const uint32_t rv = h2::callThis<uint32_t>(0x005BCC30, o8, A32(F + 0x10));
    ZMoveOnSpline_vf083_AddY(F + 0x14);
    h2::wr<uint32_t>(F, 0x10, 0u);
    h2::wr<uint32_t>(F, 0x18, 0u);
    if (geom == 0) return rv;
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    const uint32_t me = h2::callThis<uint32_t>(0x00424310, eng, A32(self));
    void* lst = h2::rdp(P(geom), 0x18);
    if (lst == nullptr) return me;
    h2::vcall<uint32_t>(lst, 18, A32(F + 0x1C));
    lst = h2::rdp(P(geom), 0x18);
    uint32_t eax = ZMoveOnSpline_vf083_V20(lst, F + 0x1C);
    while (h2::rd<uint32_t>(F, 0x1C) != 0) {
        const uint32_t a0 = h2::rd<uint32_t>(F, 0x00);
        h2::wr<uint32_t>(F, 0x0C, eax);
        h2::wr<uint32_t>(F, 0x08, me);
        h2::vcall<uint32_t>(self, 72, id, a0, A32(F + 0x08));
        const uint32_t y = h2::rd<uint32_t>(F, 0x14);
        const uint32_t z = h2::rd<uint32_t>(F, 0x18);
        const uint32_t x = h2::rd<uint32_t>(F, 0x10);
        h2::wr<uint32_t>(F, 0x30, y);
        h2::wr<uint32_t>(F, 0x34, z);
        const uint32_t a4 = h2::rd<uint32_t>(F, 0x04);
        h2::wr<uint32_t>(F, 0x2C, x);
        h2::wr<uint32_t>(F, 0x28, me);
        h2::vcall<uint32_t>(self, 72, id, a4, A32(F + 0x28));
        lst = h2::rdp(P(geom), 0x18);
        eax = ZMoveOnSpline_vf083_V20(lst, F + 0x1C);
    }
    return eax;
}

} // namespace h2::impl
