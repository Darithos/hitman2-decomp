// ZWINOBJ vtable slot 111 -- 0x004B9680 -- copy another window object's state into this one (deep-copies its 40-byte record array and its sprite table), then reset the transform.
//
//   uint32_t __thiscall ZWINOBJ_vf111(ZWINOBJ* this, ZWINOBJ* src);    // RET 4; EAX = the result of 0x005C2BE0 (always 0), or slot115's EAX when the type check fails
//
//   0x0043C870(this, src);                               // `push ebx; call` = a thunk `mov eax,[ecx]; jmp [eax+0x4c]` (this->slot19(src)), RET 4; result ignored (EAX is overwritten)
//   r = src->slot115(0x20002C);                           // 0x1CC, `mov eax,[ebx]` first: the callee's EAX at entry = src's vtable pointer
//   if (!(r & 0xFF)) return r;                            // `test al,al; jz ret`: EAX = r (slot 115 may write only AL: preloaded)
//   this->slot133();                                      // 0x214, result ignored
//   this->0x18 = src->0x18; 0x28; 0x2C; 0x24; 0x1C; byte 0x94; 0x20; 0x44; 0x48; 0x30         // in this order
//   if (src->0x96 == 0 && src->0x30 != 0) {               // copy the record array: n = this->0x34 * 40 bytes
//       pool = [[sys+0x18A0]+0x18];  p = 0x00614AB0(pool, this->0x34);  this->0x30 = p;       // `thiscall(count)` returns the block, then memcpy(p, src->0x30, n) (rep movsd; movsb n&3)
//   }
//   this->0x96 = src->0x96;
//   if (src->0x40 != 0) {                                 // the sprite table
//       this->0x38 = src->0x38;
//       this->0x3C = 0x00614AD0(pool(sys re-read), this->0x38);  this->0x40 = 0x00614AF0(pool(sys re-read), this->0x38 re-read);
//       for (i = 0; i < this->0x38; ++i) {                // unsigned compare, `jbe` when 0
//           q = (int)(src->0x40[i].ptr - src->0x30) / 40;                         // imul 0x66666667; sar 4; + sign
//           this->0x40[i].ptr = this->0x30 + q * 40;  this->0x40[i].v = src->0x40[i].v;
//           it = pool(sys re-read)->slot3(src->0x3C[i]);                          // 0x0C
//           this->0x3C[i] = this->slot128(*(uint16_t*)(it+4), it->0x24, 4);       // 0x200
//       }
//   }
//   0x0 -> this->0x4C, 0x50, 0x54;  0x005C2BE0(this+0x58);  0 -> this->0x84, 0x80, 0x7C, 0x90, 0x8C, 0x88;
//   return <EAX of 0x005C2BE0>;                           // the original's last EAX write is that callee (XOR EAX,EAX; ... RET), nothing after it touches EAX
//
// CALLEE-EAX: slot 115 is called through a loaded pointer (any class): the helper preloads EAX = src's vtable and ECX/EDX like the original, so a callee that writes only AL
// hands the vtable's upper bits back. 0x005C2BE0 writes EAX = 0 on its only path (it is returned as the callee's value). 0x00614AB0/AD0/AF0 are `thiscall(count)` thunks
// into 0x00614A60 (the call sites do not pop: RET 4); their EAX is the block pointer and is used as such. 0x0043C870 pops 4 (no `add esp` after the call).
// Globals: 0x006A8C64 (g_pSysInterface), re-read before every use exactly as the original does (copy path, table path, per loop iteration).
// NOT DRIVEN: counts large enough to overrun a block (the original would too).
// Verified in the function lab (tests/lab/ZWINOBJ_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4).
__declspec(naked) uint32_t __stdcall ZWINOBJ_vf111_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// pool = [[sys + 0x18A0] + 0x18]   (sys re-read on every call, like the original)
inline uint32_t Pool() {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const a = h2::rdp(sys, 0x18A0);
    return h2::rd<uint32_t>(a, 0x18);
}
} // namespace

uint32_t __fastcall ZWINOBJ_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x0043C870, self, P(src));
    const uint32_t svt = h2::rd<uint32_t>(src, 0);
    const uint32_t r = ZWINOBJ_vf111_CallThis1(h2::rd<uint32_t>(PP(svt), 0x1CC), P(src), svt, svt, 0x20002Cu);
    if ((r & 0xFFu) == 0u) return r;
    h2::vcall<uint32_t>(self, 133);
    h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(src, 0x18));
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(src, 0x28));
    h2::wr<uint32_t>(self, 0x2C, h2::rd<uint32_t>(src, 0x2C));
    h2::wr<uint32_t>(self, 0x24, h2::rd<uint32_t>(src, 0x24));
    h2::wr<uint32_t>(self, 0x1C, h2::rd<uint32_t>(src, 0x1C));
    h2::wr<uint8_t>(self, 0x94, h2::rd<uint8_t>(src, 0x94));
    h2::wr<uint32_t>(self, 0x20, h2::rd<uint32_t>(src, 0x20));
    h2::wr<uint32_t>(self, 0x44, h2::rd<uint32_t>(src, 0x44));
    h2::wr<uint32_t>(self, 0x48, h2::rd<uint32_t>(src, 0x48));
    h2::wr<uint32_t>(self, 0x30, h2::rd<uint32_t>(src, 0x30));
    if (h2::rd<uint8_t>(src, 0x96) == 0u && h2::rd<uint32_t>(src, 0x30) != 0u) {
        const uint32_t cnt = h2::rd<uint32_t>(self, 0x34);
        const uint32_t p = h2::callThis<uint32_t>(0x00614AB0, PP(Pool()), cnt);
        const uint32_t n = h2::rd<uint32_t>(self, 0x34) * 5u * 8u;      // this->0x34 RE-READ after the call
        h2::wr<uint32_t>(self, 0x30, p);
        const uint32_t from = h2::rd<uint32_t>(src, 0x30);
        const uint32_t dw = n >> 2;
        for (uint32_t i = 0; i < dw; ++i) h2::wr<uint32_t>(PP(p), i * 4u, h2::rd<uint32_t>(PP(from), i * 4u));
        for (uint32_t i = 0; i < (n & 3u); ++i) h2::wr<uint8_t>(PP(p), dw * 4u + i, h2::rd<uint8_t>(PP(from), dw * 4u + i));
    }
    h2::wr<uint8_t>(self, 0x96, h2::rd<uint8_t>(src, 0x96));
    if (h2::rd<uint32_t>(src, 0x40) != 0u) {
        const uint32_t cnt = h2::rd<uint32_t>(src, 0x38);
        h2::wr<uint32_t>(self, 0x38, cnt);
        h2::wr<uint32_t>(self, 0x3C, h2::callThis<uint32_t>(0x00614AD0, PP(Pool()), cnt));
        const uint32_t cnt2 = h2::rd<uint32_t>(self, 0x38);
        h2::wr<uint32_t>(self, 0x40, h2::callThis<uint32_t>(0x00614AF0, PP(Pool()), cnt2));
        for (uint32_t i = 0; i < h2::rd<uint32_t>(self, 0x38); ++i) {
            // the first check is `cmp eax,edi; jbe` (0 only); later ones are `cmp esi,eax; jc` on the re-read count: the same expression as the loop condition
            const uint32_t tbl = h2::rd<uint32_t>(src, 0x40);
            const int32_t diff = static_cast<int32_t>(h2::rd<uint32_t>(PP(tbl), i * 8u + 4u) - h2::rd<uint32_t>(src, 0x30));
            const int64_t prod = static_cast<int64_t>(diff) * static_cast<int64_t>(0x66666667);
            int32_t hi = static_cast<int32_t>(prod >> 32);
            hi >>= 4;
            hi += static_cast<int32_t>(static_cast<uint32_t>(hi) >> 31);
            const uint32_t newp = h2::rd<uint32_t>(self, 0x30) + static_cast<uint32_t>(hi) * 5u * 8u;
            const uint32_t dtbl = h2::rd<uint32_t>(self, 0x40);
            h2::wr<uint32_t>(PP(dtbl), i * 8u + 4u, newp);
            const uint32_t tbl2 = h2::rd<uint32_t>(src, 0x40);
            const uint32_t v = h2::rd<uint32_t>(PP(tbl2), i * 8u);
            const uint32_t dtbl2 = h2::rd<uint32_t>(self, 0x40);
            h2::wr<uint32_t>(PP(dtbl2), i * 8u, v);
            const uint32_t arr = h2::rd<uint32_t>(src, 0x3C);
            const uint32_t elem = h2::rd<uint32_t>(PP(arr), i * 4u);
            const void* const pool = PP(Pool());
            const uint32_t it = h2::vcall<uint32_t>(pool, 3, elem);
            const uint32_t w = h2::rd<uint32_t>(PP(it), 0x24);
            const uint32_t half = h2::rd<uint16_t>(PP(it), 4);
            const uint32_t res = h2::vcall<uint32_t>(self, 128, half, w, 4u);
            const uint32_t outArr = h2::rd<uint32_t>(self, 0x3C);
            h2::wr<uint32_t>(PP(outArr), i * 4u, res);
        }
    }
    h2::wr<uint32_t>(self, 0x54, 0u);
    h2::wr<uint32_t>(self, 0x50, 0u);
    h2::wr<uint32_t>(self, 0x4C, 0u);
    const uint32_t ret = h2::callThis<uint32_t>(0x005C2BE0, static_cast<const uint8_t*>(self) + 0x58);
    h2::wr<uint32_t>(self, 0x84, 0u);
    h2::wr<uint32_t>(self, 0x80, 0u);
    h2::wr<uint32_t>(self, 0x7C, 0u);
    h2::wr<uint32_t>(self, 0x90, 0u);
    h2::wr<uint32_t>(self, 0x8C, 0u);
    h2::wr<uint32_t>(self, 0x88, 0u);
    return ret;
}

} // namespace h2::impl
