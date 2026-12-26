// ZPlayer vtable slot 355 -- 0x0045EA30 -- place the player at a position/orientation: copy the 3x3 matrix (arg1) and the position (arg2) into the frame; unless this.vf182() says
// so, take a 0x18000-byte scratch buffer from the collision object ([g_pSysInterface]->0x18A0->0x1C .vf18), get a probe object (this.vf386(2)), run a vertical probe from
// (x, y+c, z) down to (x, y-c, z) (c = [0x0063FC90]) and, when ebx.vf19 hits, move the position to the hit point (this.vf351(1), else vf351(0)); clear this+0x591..0x59C and
// release the buffer; finally this.vf366(&matrix, &pos) and this.vf253().
//
//   uint32_t __thiscall ZPlayer_vf355(ZPlayer* this, const float* mat9, const float* pos3);     // RET 8; EAX = the full EAX of this.vf253()
//
//   frame (0x18054 bytes, `mov eax,0x18054; call __chkstk`), S = the frame base: S+0 pos{x,y,z}; S+0xC A (probe end); S+0x18 B (probe start); S+0x24 C {0,0,0}; S+0x30 the
//   36-byte matrix; S+0x54 the 0x18000-byte buffer (to the frame end).
//   S+0 = {pos[0], pos[1], pos[2]} (read in the order [4], [0], [8]);  0x005C2080(ECX = S+0x30, EDX = mat9);   // register call, `rep movsd` 9 dwords, plain RET
//   if (!(uint8_t)this.vf182()) {                                      // +0x2D8, AL only
//       col = [g_pSysInterface]->0x18A0->0x1C;  edi = col.vf18(S+0x54, 0x18000);      // +0x48, 2 args
//       ebx = this.vf386(2);  ebx->8 = edi;                            // +0x608; the result is dereferenced unchecked
//       B = {x, y + c, z};  A = {x, y - c, z};                          // x87 fld / fadd|fsub float / fstp: an __asm helper (exact under every precision control)
//       0x0045C710(this, edi, 0, &B, &A);                              // RET 16
//       0x0060ED20(ECX = edi, 0x20);                                   // RET 4
//       C = {0,0,0};  this.vf258(0);                                   // +0x408
//       if ((uint8_t)ebx.vf19(this + 0x444, &B, &A, &C)) { S+0 = A (read x, z, y; written x, z, y); this.vf351(1); } else this.vf351(0);   // +0x4C (4 args), +0x57C
//       this->0x591 = this->0x595 = this->0x599 = 0;                   // unaligned dwords
//       ([g_pSysInterface]->0x18A0->0x1C).vf19(edi);                   // re-read; +0x4C, 1 arg
//   }
//   r = this.vf366(S+0x30, S+0);  return this.vf253() with EAX = r;   // +0x5B8 (2 args), +0x3F4 (0 args)
// EAX AT THE RET: the result of this.vf253() (a `this` call: ZPlayer and ZHITMAN2 both use 0x00480960 = ZLNKWHANDS_vf253, which ends in a call of 0x0046FB30; audit_callee_eax:
// writes EAX). It is called through a naked thunk that preloads EAX = the vf366 result (the original's EAX at that call) anyway.
// R2: the frame has the original's 0x18054 bytes and offsets; every pointer handed out points into it. __chkstk itself is not called explicitly (the compiler probes the frame).
// Global read: 0x006A8C64 (pointer, 2 reads, the vf182 == 0 path only). Verified in the function lab (tests/lab/ZPlayer_vf355.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

// ecx = self ; edx = [ecx] ; eax = eaxIn ; call [edx+0x3F4]          (this.vf253() with EAX = eaxIn)
__declspec(naked) uint32_t __stdcall ZPlayer_vf355_V253(void* self, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        call dword ptr [edx + 0x3F4]
        ret  8
    }
}
// fld [src]; fadd [0x0063FC90]; fstp [plus]; fld [src]; fsub [0x0063FC90]; fstp [minus]
__declspec(naked) void __stdcall ZPlayer_vf355_PlusMinus(const void* src, void* plus, void* minus) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        fld  dword ptr [eax]
        fadd dword ptr ds:[63FC90h]
        fstp dword ptr [ecx]
        fld  dword ptr [eax]
        fsub dword ptr ds:[63FC90h]
        fstp dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZPlayer_vf355(void* self, void* /*edx*/, const void* mat9, const void* pos3) {
    alignas(4) uint8_t S[0x18054];
    {
        const uint32_t y = h2::rd<uint32_t>(pos3, 4);
        const uint32_t x = h2::rd<uint32_t>(pos3, 0);
        const uint32_t z = h2::rd<uint32_t>(pos3, 8);
        h2::wr<uint32_t>(S, 0x0, x);
        h2::wr<uint32_t>(S, 0x4, y);
        h2::wr<uint32_t>(S, 0x8, z);
    }
    reinterpret_cast<void(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C2080))(S + 0x30, mat9);
    if ((h2::vcall<uint32_t>(self, 182) & 0xFFu) == 0) {
        void* col = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x1C);
        const uint32_t edi = h2::vcall<uint32_t>(col, 18, A32(S + 0x54), 0x18000u);
        const uint32_t ebx = h2::vcall<uint32_t>(self, 386, 2u);
        h2::wr<uint32_t>(P(ebx), 8, edi);
        const uint32_t x = h2::rd<uint32_t>(S, 0x0);
        const uint32_t z = h2::rd<uint32_t>(S, 0x8);
        h2::wr<uint32_t>(S, 0x18, x);
        h2::wr<uint32_t>(S, 0x20, z);
        h2::wr<uint32_t>(S, 0x0C, x);
        h2::wr<uint32_t>(S, 0x14, z);
        ZPlayer_vf355_PlusMinus(S + 0x4, S + 0x1C, S + 0x10);
        h2::callThis<uint32_t>(0x0045C710, self, edi, 0u, A32(S + 0x18), A32(S + 0x0C));
        h2::callThis<uint32_t>(0x0060ED20, P(edi), 0x20u);
        h2::wr<uint32_t>(S, 0x24, 0u);
        h2::wr<uint32_t>(S, 0x28, 0u);
        h2::wr<uint32_t>(S, 0x2C, 0u);
        h2::vcall<uint32_t>(self, 258, 0u);
        const uint32_t hit = h2::vcall<uint32_t>(P(ebx), 19, A32(static_cast<uint8_t*>(self) + 0x444), A32(S + 0x18), A32(S + 0x0C), A32(S + 0x24));
        if ((hit & 0xFFu) != 0) {
            const uint32_t ax = h2::rd<uint32_t>(S, 0x0C);
            const uint32_t az = h2::rd<uint32_t>(S, 0x14);
            const uint32_t ay = h2::rd<uint32_t>(S, 0x10);
            h2::wr<uint32_t>(S, 0x0, ax);
            h2::wr<uint32_t>(S, 0x8, az);
            h2::wr<uint32_t>(S, 0x4, ay);
            h2::vcall<uint32_t>(self, 351, 1u);
        } else {
            h2::vcall<uint32_t>(self, 351, 0u);
        }
        h2::wr<uint32_t>(self, 0x591, 0u);
        h2::wr<uint32_t>(self, 0x595, 0u);
        h2::wr<uint32_t>(self, 0x599, 0u);
        col = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x1C);
        h2::vcall<uint32_t>(col, 19, edi);
    }
    const uint32_t r = h2::vcall<uint32_t>(self, 366, A32(S + 0x30), A32(S + 0x0));
    return ZPlayer_vf355_V253(self, r);
}

} // namespace h2::impl
