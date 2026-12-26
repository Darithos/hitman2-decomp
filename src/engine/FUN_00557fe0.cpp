// FUN_00557fe0 -- 0x00557FE0 -- saveloadmenups2.cpp: refreshes the PS2 save / load list window (scroll position and selection).
// this[0x23A] = 1; this[0x20C] = E1->vf12(0) and this[0x210] = E2->vf12(0) (+0x30; E1 = this+0xA4 and E2 = this+0x150 are embedded objects);
// 0x00556E00(this) (thiscall, none). When (int)this[0x224] <= 0: this->vf33()->vf185() (+0x84, +0x2E4) and the result of 0x00557350(this, 0x00693100, 0)
// (thiscall RET 8) is returned. Else: this[0xA0] = this[0x240]; E1->vf5() twice (+0x14; the second result v); m = this[0x224] - v - this->vf48()
// (+0xC0, no argument); this[0xA0] = min(this[0xA0], m) then max(this[0xA0], 0) (signed, re-read each time); 0x00557020(this, this[0xA0]) (RET 4);
// V = this->vf33(): V->vf180(this[0x244]) (+0x2D0, one argument) when this[0x244] != 0, else V->vf180(this[0x6E]->vf177()) (+0x2C4) with V's vtable read
// BEFORE the vf177 call (the original keeps it in EBP); W = this->vf33()->vf181() (+0x2D4); when W != 0 and W->vf115(0x80100032) (+0x1CC) returns
// AL != 0 and W->vf188() (+0x2F0) + this[0xA0] - 2 >= (int)this[0x224]: U = this->vf33(), U's vtable read, U->vf180(W->vf190(3)) (+0x2F8);
// finally r = 0x0054C9D0(this, this->vf33()->vf181(), 1) (thiscall RET 8), this[0x23B] = 0, r is returned.
//
//   uint32_t __thiscall FUN_00557fe0(void* this);   // plain RET, no stack argument (no direct caller resolved here: a vtable slot)
//   EAX AT THE RET: the result of 0x00557350 or of 0x0054C9D0 (direct calls of several hundred bytes whose every exit was not proven to write EAX:
//   both are entered through the naked preload thunk FUN_00557fe0_CallEax with the original's EAX at that call (the vf185 result / the vf181 result),
//   callee-EAX rule).
// Pop counts are the original's pushes: vf12 1, vf5 0, vf48 0, vf33 0, vf185 0, vf180 1, vf177 0, vf181 0, vf115 1, vf188 0, vf190 1 (receivers not
// identified beyond that: see the report). Written in C++ (no x87, no SEH, no global, no EDX input).
// Verified in the function lab (tests/lab/FUN_00557fe0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __fastcall(self, eaxIn, target, a, b): calls the (resolved) thiscall RET 8 target with ECX = self, EAX = eaxIn and the stack arguments a, b.
__declspec(naked) uint32_t __fastcall FUN_00557fe0_CallEax(void* /*self*/, uint32_t /*eaxIn*/, uintptr_t /*target*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [esp + 12]
        ret  12
    }
}
typedef uint32_t(__thiscall* FUN_00557fe0_Fn1)(void*, uint32_t);
uint32_t FUN_00557fe0_Slot180(void* obj, void* vt, uint32_t a) {
    return reinterpret_cast<FUN_00557fe0_Fn1>(static_cast<void**>(vt)[180])(obj, a);
}
} // namespace

uint32_t __fastcall FUN_00557fe0(void* self, void* /*edx*/) {
    uint8_t* e1 = static_cast<uint8_t*>(self) + 0xA4;
    uint8_t* e2 = static_cast<uint8_t*>(self) + 0x150;
    h2::wr<uint8_t>(self, 0x23A, 1);
    h2::wr<uint32_t>(self, 0x20C, h2::vcall<uint32_t>(e1, 12, 0u));
    h2::wr<uint32_t>(self, 0x210, h2::vcall<uint32_t>(e2, 12, 0u));
    h2::callThis<uint32_t>(0x00556E00, self);
    if (h2::rd<int32_t>(self, 0x224) <= 0) {
        const uint32_t e = h2::vcall<uint32_t>(h2::vcall<void*>(self, 33), 185);
        return FUN_00557fe0_CallEax(self, e, h2::resolveCall(0x00557350), 0x00693100u, 0u);
    }
    h2::wr<uint32_t>(self, 0xA0, h2::rd<uint32_t>(self, 0x240));
    h2::vcall<uint32_t>(e1, 5);
    const uint32_t v = h2::vcall<uint32_t>(e1, 5);
    uint32_t mu = h2::rd<uint32_t>(self, 0x224) - v;          // SUB wraps: unsigned arithmetic, signed compares below
    mu -= h2::vcall<uint32_t>(self, 48);
    const int32_t m = static_cast<int32_t>(mu);
    if (h2::rd<int32_t>(self, 0xA0) >= m) h2::wr<int32_t>(self, 0xA0, m);
    if (h2::rd<int32_t>(self, 0xA0) < 0) h2::wr<uint32_t>(self, 0xA0, 0u);
    h2::callThis<uint32_t>(0x00557020, self, h2::rd<uint32_t>(self, 0xA0));
    if (h2::rd<uint32_t>(self, 0x244) != 0) {
        void* vw = h2::vcall<void*>(self, 33);
        h2::vcall<uint32_t>(vw, 180, h2::rd<uint32_t>(self, 0x244));
    } else {
        void* vw = h2::vcall<void*>(self, 33);
        void* o = h2::rdp(self, 0x6E);
        void* vt = h2::rdp(vw, 0);
        const uint32_t k = h2::vcall<uint32_t>(o, 177);
        FUN_00557fe0_Slot180(vw, vt, k);
    }
    void* w = h2::vcall<void*>(h2::vcall<void*>(self, 33), 181);
    if (w != nullptr && (h2::vcall<uint32_t>(w, 115, 0x80100032u) & 0xFFu) != 0) {
        const uint32_t t = h2::vcall<uint32_t>(w, 188);
        if (static_cast<int32_t>(t + h2::rd<uint32_t>(self, 0xA0) - 2u) >= h2::rd<int32_t>(self, 0x224)) {   // LEA wraps
            void* u = h2::vcall<void*>(self, 33);
            void* vt = h2::rdp(u, 0);
            const uint32_t k = h2::vcall<uint32_t>(w, 190, 3u);
            FUN_00557fe0_Slot180(u, vt, k);
        }
    }
    const uint32_t x = h2::vcall<uint32_t>(h2::vcall<void*>(self, 33), 181);
    const uint32_t r = FUN_00557fe0_CallEax(self, x, h2::resolveCall(0x0054C9D0), x, 1u);
    h2::wr<uint8_t>(self, 0x23B, 0);
    return r;
}

} // namespace h2::impl
