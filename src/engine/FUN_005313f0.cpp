// FUN_005313f0 -- 0x005313F0 -- sysmemnew.h (inline), constructor-like initialiser of a gfx-handler holder (the object stores its owner data and, unless a6 is given, creates the child window
// the holder draws through): __thiscall with SIX stack arguments, RET 0x18, returns this.
//
//   void* __thiscall FUN_005313f0(void* this, void* a1, void* a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18; ECX = this (`mov esi,ecx`)
//
//   [this+8] = a6;  [this+0] = a2;  [this+4] = a3;
//   A = a1->slot170();          // 0x2A8 / 4: ZWINGROUP slot 170 = 0x004B9180, RET 0
//   H = A->slot203();           // 0x32C / 4: ZWINDOWS slot 203 = 0x004BD020 (`mov eax,[ecx+0x1D4]`), RET 0: H = the gfx handler = a CGfxHandlerHitman2 (vtable of 0x00533C10 in slot 180: RET 28)
//   if ([this+8] == 0) {
//       r = [[[g_pSysInterface]+0x98]+0xAE0]->slot0(0x00690F98, [a2+4]);                        // 2 stack args
//       o = H->slot180(a1, r, a5, 0, 0x1F4, 0xC, 0);  [this+8] = o;                             // 0x2D0 / 4, SEVEN stack args: CGfxHandlerHitman2 slot 180 = 0x00533C10 RET 28 (the
//                                                                                              //  base ZWinGfxHandler slot 180 = 0x004BC820 pops 0: the MIXED-POP site of rule (m); the receiver is the subclass)
//       [this+8]->slot50(0);                                                                    // 0xC8 / 4, 1 arg (ZBUTTON / ZWINDOWS-family slot 50 = RET 4)
//       for (i = 0; i < 4; ++i) { w = H->slot175([this+8], 0x006A537C);  [this+0xC+4*i] = w;  w->slot143(0); }   // 0x2BC / 4: ZWinGfxHandler / CGfxHandlerHitman2 slot 175 = 0x004BC1E0 RET 8; 0x23C / 4: 1 arg
//   }
//   0x00531810(ecx = this);                                                                     // plain RET
//   if (a4 != 0) { [this+8]->slot180(8);  [this+8]->slot180(1); }                              // 1 stack arg each (ZWINDOWS / ZBUTTON slot 180 = RET 4); [this+8] re-read before each call
//   return this;                                                                                // `mov eax,esi`: EAX is fully written, no virtual result reaches it
//
// Written as C++ (loop, ifs). receiver classes: H = CGfxHandlerHitman2 (identified from the pushes: 7 args only match its slot 180); a1 / A / [this+8] / w unknown beyond the slot's pop counts
// above (receiver unknown slots 170 / 203 / 0 / 50 / 143). Not a leftover-push function: every call pops what is pushed for its identified receiver (RET 28 / 8 / 4 / 4). Globals: 0x006A8C64
// (g_pSysInterface) read once on the creation path (unchecked pointer). The padding `lea esp,[esp]` at 0x0053147C (4 bytes) lies in the loop head: pad 0x0053147C(4 bytes, skipped).
// EDX is not read after any call (every use is after a reload). Callee-EAX: the virtual results are used as pointers only; a slot that returns without writing EAX would hand the original the
// EAX it had at the call (not reproduced: limit noted in the test header).
// Verified in the function lab (tests/lab/FUN_005313f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005313f0(void* self, void* /*edx*/, void* a1, void* a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    h2::wr<uint32_t>(self, 8, a6);
    h2::wr<void*>(self, 0, a2);
    h2::wr<uint32_t>(self, 4, a3);
    void* const A = h2::vcall<void*>(a1, 170);
    void* const H = h2::vcall<void*>(A, 203);
    if (h2::rd<uint32_t>(self, 8) == 0) {
        void* const sys = h2::gp(0x006A8C64);
        void* const eng = h2::rdp(sys, 0x98);
        const uint32_t x = h2::rd<uint32_t>(a2, 4);
        void* const O = h2::rdp(eng, 0xAE0);
        void* const r = h2::vcall<void*>(O, 0, 0x00690F98u, x);
        void* const o = h2::vcall<void*>(H, 180, a1, r, a5, 0u, 0x1F4u, 0xCu, 0u);
        h2::wr<void*>(self, 8, o);
        h2::vcall<uint32_t>(h2::rdp(self, 8), 50, 0u);
        for (unsigned i = 0; i < 4; ++i) {
            void* const w = h2::vcall<void*>(H, 175, h2::rdp(self, 8), 0x006A537Cu);
            h2::wr<void*>(self, 0xC + 4 * i, w);
            h2::vcall<uint32_t>(w, 143, 0u);
        }
    }
    h2::callThis<uint32_t>(0x00531810, self);
    if (a4 != 0) {
        h2::vcall<uint32_t>(h2::rdp(self, 8), 180, 8u);
        h2::vcall<uint32_t>(h2::rdp(self, 8), 180, 1u);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
