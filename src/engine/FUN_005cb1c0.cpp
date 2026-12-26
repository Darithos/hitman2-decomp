// FUN_005cb1c0 -- 0x005CB1C0 -- zrunmatposanim.cpp: find the chunk with id `key` among the sub-chunks of chunk header `h`; for the ids 0x100001 / 0x100002 build a 0x1C-byte
// array descriptor for its payload and hand it to the member object at this+0xC (vf1).
//
//   uint32_t __thiscall FUN_005cb1c0(void* this, uint32_t* h, uint32_t key);   // RET 8 (no caller-visible stack writes)
//
//   f = h[1];  if (f >= 0) return f;                                             // only "has children" headers (bit 31) are searched
//   p = (f & 0x40000000) ? h + 5 + h[4] : h + 4;   if (!p) return f;              // first child
//   n = h[3];  if (n <= 0) return n;                                              // child count (bit 31 is always set here, see cov_waiver)
//   for (;;) { if (p[0] == key) break;  p = (uint8_t*)p + (p[1] & 0x3FFFFFFF);  if (--n <= 0) return n; }
//   v = p[1]; t = v & 0xC0000000;  big = t is 0x40000000 / 0x80000000 / 0xC0000000;
//   len = big ? (v & 0x3FFFFFFF) - p[2] : v - 8;
//   cnt = len == 0 ? 0 : (t == 0x40000000 ? p[3] : t == 0xC0000000 ? p[4] : 1);
//   data = big ? (uint8_t*)p + p[2] : p + 2;
//   if (key < 0x100001 || key > 0x100002) return cnt;
//   A = *(void**)[0x006643CC] (the allocator object, global 0x006A8C58);  d = A ? A->vf1(0x1C) (+4, 1 arg) : malloc 0x005A0D7B(0x1C) (cdecl);
//   d[0] = 8;  d[5] = d[0] + data;  d[1] = key;  d[2] = data;  d[3] = (cnt - 1) * d[0] + data;  d[4] = data;
//   return (this+0xC)->vf1(d);                                                   // call [[this+0xC]+4], 1 arg
//
// EAX AT THE RETS: f, n (<= 0, the loop's 0 included), cnt, or the vf1 result. Callee-EAX: the final vf1 result is EAX, and the allocator's vf1 result is used, so both virtual calls
// go through naked thunks that enter the callee with the original's EAX (the descriptor pointer / the allocator global's address 0x006A8C58 read from 0x006643CC).
// receiver unknown slot 1 (allocator object and the member at this+0xC; the class of neither is known here).
// pad 005CB20C(4 bytes, executed: `lea esp,[esp]` before the loop head, not reproduced).
// cov_waiver +0x3E..+0x3F (0x005CB1FE `xor eax,eax`): reached only by the `jns` at 0x005CB1F2 after `test eax,eax` on the same f that the `jns` at 0x005CB1CF has already shown negative.
// Verified in the function lab (tests/lab/FUN_005cb1c0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj ; EAX = eaxIn ; push a ; call [[obj]+4]
__declspec(naked) uint32_t __stdcall FCB1C0_CallVf1(void* /*obj*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005cb1c0(void* self, void* /*edx*/, void* h, uint32_t key) {
    const int32_t f = rd<int32_t>(h, 4);
    if (f >= 0) return static_cast<uint32_t>(f);
    uint8_t* p = (f & 0x40000000) ? static_cast<uint8_t*>(h) + rd<uint32_t>(h, 0x10) * 4 + 0x14 : static_cast<uint8_t*>(h) + 0x10;
    if (!p) return static_cast<uint32_t>(f);
    int32_t n = rd<int32_t>(h, 0xc);
    if (n <= 0) return static_cast<uint32_t>(n);
    for (;;) {
        if (rd<uint32_t>(p, 0) == key) break;
        p += rd<uint32_t>(p, 4) & 0x3fffffffu;
        --n;
        if (n <= 0) return static_cast<uint32_t>(n);
    }
    const uint32_t v = rd<uint32_t>(p, 4);
    const uint32_t t = v & 0xc0000000u;
    const bool big = t == 0x40000000u || t == 0x80000000u || t == 0xc0000000u;
    uint32_t len;
    if (big) {
        const uint32_t off = rd<uint32_t>(p, 8);
        len = (v & 0x3fffffffu) - off;
    } else {
        len = v - 8;
    }
    uint32_t cnt;
    if (len == 0) cnt = 0;
    else if (t == 0x40000000u) cnt = rd<uint32_t>(p, 0xc);
    else if (t == 0xc0000000u) cnt = rd<uint32_t>(p, 0x10);
    else cnt = 1;
    uint8_t* const data = big ? p + rd<uint32_t>(p, 8) : p + 8;
    if (key < 0x100001u || key > 0x100002u) return cnt;
    const uint32_t ga = h2::g<uint32_t>(0x006643CC);
    void* const alloc = h2::gp(ga);
    uint8_t* d;
    if (alloc) d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(FCB1C0_CallVf1(alloc, 0x1c, ga)));
    else d = h2::callCdecl<uint8_t*>(0x005A0D7B, 0x1cu);
    wr<uint32_t>(d, 0, 8);
    const uint32_t e = rd<uint32_t>(d, 0);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data));
    wr<uint32_t>(d, 0x14, e + base);
    wr<uint32_t>(d, 4, key);
    wr<uint32_t>(d, 8, base);
    wr<uint32_t>(d, 0xc, (cnt - 1) * e + base);
    wr<uint32_t>(d, 0x10, base);
    const uint32_t dv = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(d));
    return FCB1C0_CallVf1(static_cast<uint8_t*>(self) + 0xc, dv, dv);
}

} // namespace h2::impl
