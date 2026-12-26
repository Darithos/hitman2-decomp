// FUN_0053bb60 -- 0x0053BB60 -- guimain.cpp: shows (s != null) or hides (s == null) a two-line text box of the GUI main object and sets its text.
// Only when this[0x150] (text object A; B = this[0x154] is its twin) is set and sys->vf26() (+0x68, no argument) -> T has T->vf21(0x00691750, 1)
// (+0x54) != 0: f = byte this[0xD6A] (read once);
//  s != null: this[0xD6A] = f | 0x40; A->vf48(0), B->vf48(0) (+0xC0); when *s != 0: A->vf149(s) (+0x254, one argument) and B->vf149(A[0x9C])
//   (A and B re-read); else A->vf151(), B->vf151() (+0x25C, none) and 0x005636B0(this[0xC28], 0); then this->vf33()[0x68]->vf141() (+0x84, +0x234);
//   s is compared (inlined strcmp: byte pairs, SBB / SBB) with the .data string at 0x006A537C: equal -> 0x005636B0(this[0xC28], 0), then when bit 6 of
//   this[0xD6A] (re-read) is set this[0x126]->vf142() (+0x238), and the bit is cleared (AND 0xBF); different -> this[0xD6A] |= 0x40 (re-read), the
//   `test bl,al ; jnz` that follows is ALWAYS taken (bit 6 was just set), so the this[0x126]->vf141() call at 0x0053BCB3..0x0053BCBB is dead code, and
//   0x005636B0(this[0xC28], 1).
//  s == null: when f has bit 6, this[0x126]->vf142(); this[0xD6A] &= 0xBF; A->vf151(), B->vf151(); then (as on the early exits) 0x005636B0(this[0xC28], 0).
//
//   uint32_t __thiscall FUN_0053bb60(void* this, const char* s);   // RET 4 (no direct caller resolved here)
//   EAX AT THE RET: the result of the last 0x005636B0 call (it writes EAX on every path: `mov eax,ecx` first, or its tail call's result), or on the
//   "equal" path with bit 6 set the this[0x126]->vf142() result: a virtual call through a loaded pointer whose entry EAX is that object's vtable,
//   called through the naked preload thunk FUN_0053bb60_Vf142 (callee-EAX rule).
// Pop counts are the original's pushes: vf48 1, vf149 1, vf151 0, vf141 0, vf142 0, vf21 2, vf26 0, vf33 0 (receivers not identified beyond that: see
// the report). Globals: 0x006A8C64 (read once), the string at 0x006A537C (read byte-wise by the inlined compare). Written in C++ (no x87, no SEH).
// Verified in the function lab (tests/lab/FUN_0053bb60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __fastcall(obj): obj->vf142() (+0x238) entered with ECX = obj and EAX = obj's vtable (the original's EAX at that call).
__declspec(naked) uint32_t __fastcall FUN_0053bb60_Vf142(void* /*obj*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x238]
        ret
    }
}
// The inlined strcmp of the original (pairs of bytes): 0 when equal, else nonzero; reads the .data string through the accessor.
uint32_t FUN_0053bb60_Cmp(const char* s) {
    uint32_t i = 0;
    for (;;) {
        const uint8_t a = static_cast<uint8_t>(s[i]);
        if (a != h2::g<uint8_t>(0x006A537C + i)) return 1u;
        if (a == 0) return 0u;
        const uint8_t b = static_cast<uint8_t>(s[i + 1]);
        if (b != h2::g<uint8_t>(0x006A537C + i + 1)) return 1u;
        i += 2;
        if (b == 0) return 0u;
    }
}
} // namespace

uint32_t __fastcall FUN_0053bb60(void* self, void* /*edx*/, const char* s) {
    if (h2::rd<uint32_t>(self, 0x150) != 0) {
        void* t = h2::vcall<void*>(h2::gp(0x006A8C64), 26);
        if (h2::vcall<uint32_t>(t, 21, 0x00691750u, 1u) != 0) {
            const uint8_t f = h2::rd<uint8_t>(self, 0xD6A);
            if (s != nullptr) {
                h2::wr<uint8_t>(self, 0xD6A, static_cast<uint8_t>(f | 0x40));
                h2::vcall<uint32_t>(h2::rdp(self, 0x150), 48, 0u);
                h2::vcall<uint32_t>(h2::rdp(self, 0x154), 48, 0u);
                if (*s != 0) {
                    h2::vcall<uint32_t>(h2::rdp(self, 0x150), 149, s);
                    void* a = h2::rdp(self, 0x150);
                    void* b = h2::rdp(self, 0x154);
                    h2::vcall<uint32_t>(b, 149, h2::rd<uint32_t>(a, 0x9C));
                } else {
                    h2::vcall<uint32_t>(h2::rdp(self, 0x150), 151);
                    h2::vcall<uint32_t>(h2::rdp(self, 0x154), 151);
                    h2::callThis<uint32_t>(0x005636B0, h2::rdp(self, 0xC28), 0u);
                }
                h2::vcall<uint32_t>(h2::rdp(h2::vcall<void*>(self, 33), 0x68), 141);
                if (FUN_0053bb60_Cmp(s) == 0) {
                    uint32_t r = h2::callThis<uint32_t>(0x005636B0, h2::rdp(self, 0xC28), 0u);
                    if (h2::rd<uint8_t>(self, 0xD6A) & 0x40) r = FUN_0053bb60_Vf142(h2::rdp(self, 0x126));
                    h2::wr<uint8_t>(self, 0xD6A, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0xD6A) & 0xBF));
                    return r;
                }
                const uint8_t g2 = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0xD6A) | 0x40);
                h2::wr<uint8_t>(self, 0xD6A, g2);
                // the original's `test bl,al ; jnz` here is always taken (g2 has bit 6): its vf141 call is dead code (cov_waiver in the report)
                return h2::callThis<uint32_t>(0x005636B0, h2::rdp(self, 0xC28), 1u);
            }
            if (f & 0x40) FUN_0053bb60_Vf142(h2::rdp(self, 0x126));
            h2::wr<uint8_t>(self, 0xD6A, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0xD6A) & 0xBF));
            h2::vcall<uint32_t>(h2::rdp(self, 0x150), 151);
            h2::vcall<uint32_t>(h2::rdp(self, 0x154), 151);
        }
    }
    return h2::callThis<uint32_t>(0x005636B0, h2::rdp(self, 0xC28), 0u);
}

} // namespace h2::impl
