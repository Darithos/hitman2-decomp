// ZHITMAN2 vtable slot 83 -- 0x00513370 -- (re)initialise the Hitman: base init 0x0045C3D0, own geom ref, difficulty from [g_pSysInterface]+0x7A0 (-1 -> 2) selecting one of
// three global dwords for this+0x11F0 (any other value calls the handler stored in the global 0x006A8C88, or hits an `int3` when it is null), 0x00520A90, two named values
// read through the engine's settings object (0x00422270 -> vf34) forwarded to this.vf71 with a looked-up id each, this.vf61("...", -1) and two vf20 calls on its result,
// the chain this.vf9().vf9().vf144 x4 resolving this+0x1148 / this+0x114C (+ 0x005BE310 and this.vf157 when found), this+0xC95 = 1, and a third value (0x00422260 -> vf34)
// stored at this+0xC97 that sets this+0xD76 (2: 50.0f, 3: 40.0f) and copies it to this+0xD72.
//
//   uint32_t __thiscall ZHITMAN2_vf083(ZHITMAN2* this);       // plain RET; EAX: see below
//
//   L = the 4-byte stack slot of the original's `push ecx` (the only local; the out-parameter of the three vf34 calls)
//   0x0045C3D0(this);  this->0xB6D = 0x00424310(eng, this);                              // eng = [g_pSysInterface]->0x98, the global re-read before every use (7 reads)
//   this->0x120C = [sys+0x7A0]; if (== -1) this->0x120C = 2;
//   switch (this->0x120C /*re-read*/) { 0: this->0x11F0 = [0x0068EA54]; 1: [0x0068EA5C]; 2: [0x0068EA48];
//       default: fn = [0x006A8C88]; if (fn) fn(ECX = the sys pointer read above) else int3 (then falls through like the original) }
//   this->0x1208 = 0;  0x00520A90(this);
//   o = 0x00422270(eng);  L = 0;  o.vf34(&g 0x00688A04, &L);                              // +0x88 (2 args)
//   a = this->0xB6D;  vt = [this] (cached);  this->0xB71 = L;
//   r = 0x004206E0(eng, &g 0x0068F364, 0, &g 0x0068F2CC, 0x495);  vt[71](this, this->0xB71 /*re-read*/, r, a);     // a = the OUTER call's first push (before the inner call)
//   this->0x1182 = 0;  e = this.vf61(&g 0x0068F340, -1);  if (e) { e.vf20(1, 0, 0); e.vf20(2, 0, 0); }               // +0xF4, +0x50
//   o = 0x00422270(eng);  L = 0;  o.vf34(&g 0x006862B0, &L);
//   a = this->0xB6D;  vt = [this];  r = 0x004206E0(eng, &g 0x00689700, 0, &g 0x0068F2CC, 0x4A3);  vt[71](this, L, r, a);
//   d = this.vf9().vf9().vf144(&g 0x0068F330, 0);                                         // +0x24, +0x24, +0x240: all unchecked
//   this->0x1148 = d.vf144(&g 0x0068074C, 0);  y = d.vf144(&g 0x0068F324, 0).vf144(&g 0x0068F320, 0);  this->0x114C = y;
//   if (y) { 0x005BE310(ECX = y->8, 1);  this.vf157((this->0x114C)->8, 0xC, 0, 0); }      // RET 4; +0x274 (4 args)
//   (byte) this->0xC95 = 1;  o = 0x00422260(eng);  L = 0;  o.vf34(&g 0x0068CA18, &L);  this->0xC97 = L;
//   2: this->0xD76 = 50.0f; this->0xD72 = this->0xD76; return L (= 2)   3: this->0xD76 = 40.0f; return this->0xD72 = this->0xD76 (re-read: EAX = 0x42200000)
//   else: this->0xD72 = this->0xD76; return L
// EAX AT THE RETs: L (2 or any value other than 3) or the re-read this->0xD76 (40.0f bits); full EAX, no callee result.
// Globals read: 0x006A8C64 (pointer, 7 reads), 0x0068EA48 / 0x0068EA54 / 0x0068EA5C (dwords), 0x006A8C88 (a function pointer, called; null -> int3).
// Verified in the function lab (tests/lab/ZHITMAN2_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

// ecx = self ; push c ; push b ; push a ; call [vt+0x11C]               (this.vf71(a, b, c) through a vtable pointer read earlier)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf083_V71(uint32_t vt, void* self, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x11C]
        ret  20
    }
}
// ecx = ecxv ; call fn                                                  (`call eax` with EAX = [0x006A8C88], ECX = the sys pointer)
__declspec(naked) void __stdcall ZHITMAN2_vf083_CallEcx(uint32_t fn, uint32_t ecxv) {
    __asm {
        mov  ecx, [esp + 8]
        call dword ptr [esp + 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf083(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint32_t L;
    h2::callThis<uint32_t>(0x0045C3D0, self);
    {
        void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::wr<uint32_t>(s, 0xB6D, h2::callThis<uint32_t>(0x00424310, eng, A32(self)));
    }
    const uint32_t sysv = h2::g<uint32_t>(0x006A8C64);
    {
        const uint32_t v = h2::rd<uint32_t>(P(sysv), 0x7A0);
        h2::wr<uint32_t>(s, 0x120C, v);
        if (v == 0xFFFFFFFFu) h2::wr<uint32_t>(s, 0x120C, 2u);
    }
    const uint32_t m = h2::rd<uint32_t>(s, 0x120C);
    if (m == 0) h2::wr<uint32_t>(s, 0x11F0, h2::g<uint32_t>(0x0068EA54));
    else if (m == 1) h2::wr<uint32_t>(s, 0x11F0, h2::g<uint32_t>(0x0068EA5C));
    else if (m == 2) h2::wr<uint32_t>(s, 0x11F0, h2::g<uint32_t>(0x0068EA48));
    else {
        const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
        if (fn != 0) ZHITMAN2_vf083_CallEcx(fn, sysv);
        else __debugbreak();                                     // the original's `int3` (0x005133FE); execution continues below like there
    }
    h2::wr<uint32_t>(s, 0x1208, 0u);
    h2::callThis<uint32_t>(0x00520A90, self);
    {
        void* o = P(h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98)));
        L = 0;
        h2::vcall<uint32_t>(o, 34, A32(h2::gaddr(0x00688A04)), A32(&L));
        const uint32_t a = h2::rd<uint32_t>(s, 0xB6D);
        const uint32_t l = L;
        const uint32_t vt = h2::rd<uint32_t>(s, 0);
        h2::wr<uint32_t>(s, 0xB71, l);
        void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, A32(h2::gaddr(0x0068F364)), 0u, A32(h2::gaddr(0x0068F2CC)), 0x495u);
        ZHITMAN2_vf083_V71(vt, self, h2::rd<uint32_t>(s, 0xB71), r, a);
    }
    h2::wr<uint32_t>(s, 0x1182, 0u);
    {
        void* e = P(h2::vcall<uint32_t>(self, 61, A32(h2::gaddr(0x0068F340)), 0xFFFFFFFFu));
        if (e != nullptr) {
            h2::vcall<uint32_t>(e, 20, 1u, 0u, 0u);
            h2::vcall<uint32_t>(e, 20, 2u, 0u, 0u);
        }
    }
    {
        void* o = P(h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98)));
        L = 0;
        h2::vcall<uint32_t>(o, 34, A32(h2::gaddr(0x006862B0)), A32(&L));
        const uint32_t a = h2::rd<uint32_t>(s, 0xB6D);
        void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t vt = h2::rd<uint32_t>(s, 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, A32(h2::gaddr(0x00689700)), 0u, A32(h2::gaddr(0x0068F2CC)), 0x4A3u);
        ZHITMAN2_vf083_V71(vt, self, L, r, a);
    }
    {
        void* a9 = P(h2::vcall<uint32_t>(self, 9));
        void* b9 = P(h2::vcall<uint32_t>(a9, 9));
        void* d = P(h2::vcall<uint32_t>(b9, 144, A32(h2::gaddr(0x0068F330)), 0u));
        const uint32_t x = h2::vcall<uint32_t>(d, 144, A32(h2::gaddr(0x0068074C)), 0u);
        h2::wr<uint32_t>(s, 0x1148, x);
        void* x2 = P(h2::vcall<uint32_t>(d, 144, A32(h2::gaddr(0x0068F324)), 0u));
        const uint32_t y = h2::vcall<uint32_t>(x2, 144, A32(h2::gaddr(0x0068F320)), 0u);
        h2::wr<uint32_t>(s, 0x114C, y);
        if (y != 0) {
            h2::callThis<uint32_t>(0x005BE310, h2::rdp(P(y), 8), 1u);
            const uint32_t e8 = h2::rd<uint32_t>(h2::rdp(s, 0x114C), 8);
            h2::vcall<uint32_t>(self, 157, e8, 0xCu, 0u, 0u);
        }
    }
    h2::wr<uint8_t>(s, 0xC95, 1u);
    {
        void* o = P(h2::callThis<uint32_t>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98)));
        L = 0;
        h2::vcall<uint32_t>(o, 34, A32(h2::gaddr(0x0068CA18)), A32(&L));
    }
    const uint32_t v = L;
    h2::wr<uint32_t>(s, 0xC97, v);
    if (v == 2) {
        h2::wr<uint32_t>(s, 0xD76, 0x42480000u);
        h2::wr<uint32_t>(s, 0xD72, h2::rd<uint32_t>(s, 0xD76));
        return v;
    }
    if (v == 3) {
        h2::wr<uint32_t>(s, 0xD76, 0x42200000u);
        const uint32_t t = h2::rd<uint32_t>(s, 0xD76);
        h2::wr<uint32_t>(s, 0xD72, t);
        return t;
    }
    h2::wr<uint32_t>(s, 0xD72, h2::rd<uint32_t>(s, 0xD76));
    return v;
}

} // namespace h2::impl
