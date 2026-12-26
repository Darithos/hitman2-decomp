// ZSNDOBJ::Start -- 0x00454880 -- zsndobj.cpp: starts a sound object unless its owner has bit 10 of [owner+0x3C] set.
//   o = [this+8];  if (bit 10 of [o+0x3C] is set) return o;                                // `shr ecx,10 ; not cl ; test cl,1`: the early exit leaves EAX = o
//   t = [g_pSysInterface + 0x189C];  if (t == 0) return this->vf127(1);                    // +0x1FC, 1 arg; entered with EAX = [this] (the vtable pointer)
//   s = [this+0x18];  [s+4] = 3;  ok = ([g_pSysInterface + 0x189C] (re-read))->vf18([this+0x1C]) & 0xFF;       // +0x48, 1 arg, AL tested
//   if (!ok) { s = [this+0x18];  [s+0x3C] &= 2;  if (([s+0x3C]) == 0) return s;  return this->vf127(1); }      // `and dword [eax+0x3c],2`: stores the masked word, ZF = no bit 1: EAX = s
//   copy [o+0x24..0x2C] -> [s+0x10..0x18] and [o+0..8] -> [s+0x1C..0x24] (o = [this+8], s = [this+0x18] re-read);
//   e = [g_pSysInterface + 0x98];  if (byte [e+0xB9B]) e = this->vf46(1);                  // +0xB8, 1 arg; entered with EAX = e (the engine object)
//   [this+0x20] = 1 (byte);  return e
//
//   uint32_t __thiscall ZSNDOBJ_Start(void* this);   // plain RET, no stack argument (a thiscall method without arguments)
//   EAX AT THE RET: o / s / e (full loads) or the result of a vf127 / vf46 call, entered with EAX = [this] (vf127) or the engine object (vf46): partial-EAX callees hand that back, so both go through naked
//   preload thunks (callee-EAX rule) and the lab mocks are naked pass-throughs. The vf18 result is only tested through AL.
//   Slots: this vf127 (+0x1FC) / vf46 (+0xB8), t->vf18 (+0x48): receiver unknown slots 127 / 46 / 18 (the class of this is not identified; vf18 is on the object at [g_pSysInterface+0x189C]).
//   Global: g_pSysInterface 0x006A8C64 (pointer, read three times unchecked, as in the original: +0x189C twice, +0x98 once).
// Verified in the function lab (tests/lab/ZSNDOBJ_Start.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// obj->vf[slotByteOffset/4](arg) entered with EAX = eaxIn; 1 stack arg.
__declspec(naked) uint32_t __stdcall ZSNDOBJ_Start_VcallEax(void* /*obj*/, uint32_t /*slotByteOffset*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 16]
        mov  edx, dword ptr [ecx]
        add  edx, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZSNDOBJ_Start(void* self, void* /*edx*/) {
    void* const o = h2::rdp(self, 8);
    const uint32_t flags = h2::rd<uint32_t>(o, 0x3C);
    if (((~(flags >> 10)) & 1u) == 0) return P(o);
    void* const t0 = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (t0 == nullptr) return ZSNDOBJ_Start_VcallEax(self, 0x1FC, 1u, h2::rd<uint32_t>(self, 0));
    void* s = h2::rdp(self, 0x18);
    h2::wr<uint32_t>(s, 4, 3u);
    void* const t = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    const uint32_t arg = h2::rd<uint32_t>(self, 0x1C);
    const uint32_t ok = h2::vcall<uint32_t>(t, 18, arg);
    if ((ok & 0xFFu) == 0) {
        s = h2::rdp(self, 0x18);
        const uint32_t m = h2::rd<uint32_t>(s, 0x3C) & 2u;
        h2::wr<uint32_t>(s, 0x3C, m);
        if (m == 0) return P(s);
        return ZSNDOBJ_Start_VcallEax(self, 0x1FC, 1u, h2::rd<uint32_t>(self, 0));
    }
    {
        void* const a = h2::rdp(self, 8);
        void* const b = h2::rdp(self, 0x18);
        h2::wr<uint32_t>(b, 0x10, h2::rd<uint32_t>(a, 0x24));
        h2::wr<uint32_t>(b, 0x14, h2::rd<uint32_t>(a, 0x28));
        h2::wr<uint32_t>(b, 0x18, h2::rd<uint32_t>(a, 0x2C));
    }
    {
        void* const a = h2::rdp(self, 8);
        void* const b = h2::rdp(self, 0x18);
        h2::wr<uint32_t>(b, 0x1C, h2::rd<uint32_t>(a, 0));
        h2::wr<uint32_t>(b, 0x20, h2::rd<uint32_t>(a, 4));
        h2::wr<uint32_t>(b, 0x24, h2::rd<uint32_t>(a, 8));
    }
    void* const e = h2::rdp(h2::gp(0x006A8C64), 0x98);
    uint32_t r = P(e);
    if (h2::rd<uint8_t>(e, 0xB9B) != 0) r = ZSNDOBJ_Start_VcallEax(self, 0xB8, 1u, P(e));
    h2::wr<uint8_t>(self, 0x20, 1);
    return r;
}

} // namespace h2::impl
