// ZItemButton vtable slot 87 -- 0x00478220 -- message handler `(id, b)`: the "press" id forwards the object's handle to vf71, the "release" id calls vf171(0, 0); everything else goes to the base handler.
//
//   uint32_t __thiscall ZItemButton_vf087(ZItemButton* this, uint32_t id, ZEntity* b);      // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   if ([this+0x60] != 0) {
//       if ((uint16_t)id == (uint16_t)[this+0x7C]) {                                          // word compare: DI against the word at +0x7C
//           b.vf34(0x006872B0 /*address of a global*/, &out);                                  // vtable +0x88, 2 stack args (RET 8): `out` = the CALLER'S SECOND ARGUMENT SLOT in the original
//                                                                                              //   (`lea ecx,[esp+0x14]` after 3 pushes = entry ESP + 8), a dword the callee fills; its initial value is `b`
//           if (out == 3 && [this+0x82] != 0) {
//               sm = [0x006A8C58]; h = 0 / lookup:                                             // the g_pSysMem handle lookup of `this`, same sequence as ZItem_vf187:
//                   if (sm.vf7(this) != 0) h = 0;                                              //   vtable +0x1C, 1 stack arg, only the whole EAX tested
//                   else { sm = [0x006A8C58] (re-read); f = [sm+8];
//                          if (f != 0 && [sm+0xC] <= this && this < [sm+0x10]) h = f(ecx = this);   // `call eax`, EAX = f at the call (callee-EAX preload thunk)
//                          else { h = [this-4]; if (h == 0) { sm.vf41(this); h = [this-4]; } } }  //   vtable +0xA4, 1 stack arg, result ignored; [this-4] re-read
//               this.vf71([this+0x82], (uint32_t)(uint16_t)[this+0x86], h);                    // vtable +0x11C, 3 stack args (RET 12); [this+0x82] RE-READ; result ignored
//           }
//       } else if ((uint16_t)id == (uint16_t)[this+0x86]) {
//           this.vf171(0, 0);                                                                  // vtable +0x2AC, 2 stack args (RET 8), result ignored
//           return 0;                                                                          // (this path does NOT call the base handler)
//       }
//   }
//   0x004747D0(ecx = this, id, b);                                                             // base handler (__thiscall, RET 8), result ignored
//   return 0;
//
// EAX AT THE RET: `xor eax,eax` before every ret: always 0 (uint32_t, not bool). No callee result reaches EAX; the callee-EAX preload is only needed where a result is used as a value: the function
// pointer call `call eax` (EAX = f at the call, ZItemButton_vf087_CallFp) whose result is the handle h passed to vf71. ZSysMem slot 7 (0x0041A6C0) and slot 41 (0x0041AC70) are statically not partial-EAX writers.
// LOCALS (R2): `out` lives in the caller's argument slot in the original; the callee b.vf34 writes a dword there (the original has no larger local). Here a 16-byte local initialised {b, 0, 0, 0}
// (the slot's initial value is `b`; a callee that leaves it alone makes `out == b` instead of 3). The lab mock writes exactly the one dword.
// Unchecked by the lab: the real b.vf34 (slots 34 of the ZGEOM family are 1-arg methods; the receiver here is a message/entity object whose method takes (name, out) -- its pop count is taken from
// the call site's 2 pushes), the real function pointer [sm+8], what the real callee writes through `out` (assumed: one dword).
// Globals: 0x006A8C58 (pointer, once or twice per call on the press path). Address-of: 0x006872B0. Verified in the function lab (tests/lab/ZItemButton_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,edx ; call edx   -- the global function pointer is entered with EAX = its own address, ECX = this (an original `call eax`)
__declspec(naked) uint32_t __stdcall ZItemButton_vf087_CallFp(uint32_t /*fn*/, uint32_t /*ecxv*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, edx
        call edx
        ret  8
    }
}
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemButton_vf087(void* self, void* /*edx*/, uint32_t id, void* b) {
    if (h2::rd<uint32_t>(self, 0x60) != 0u) {
        if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x7C)) {
            volatile uint32_t out[4] = {A(b), 0u, 0u, 0u};         // the original's out slot: the caller's 2nd argument (= b) with 16 bytes of room
            h2::vcall<uint32_t>(b, 34, h2::gaddr(0x006872B0), const_cast<uint32_t*>(&out[0]));
            if (out[0] == 3u && h2::rd<uint32_t>(self, 0x82) != 0u) {
                const uint32_t me = A(self);
                uint32_t h;
                void* const sm = h2::gp(0x006A8C58);
                if (h2::vcall<uint32_t>(sm, 7, me) != 0u) {
                    h = 0u;
                } else {
                    void* const sm2 = h2::gp(0x006A8C58);
                    const uint32_t f = h2::rd<uint32_t>(sm2, 8);
                    if (f != 0u && h2::rd<uint32_t>(sm2, 0xC) <= me && me < h2::rd<uint32_t>(sm2, 0x10)) {
                        h = ZItemButton_vf087_CallFp(f, me);
                    } else {
                        h = h2::rd<uint32_t>(P(me - 4u), 0);
                        if (h == 0u) {
                            h2::vcall<uint32_t>(sm2, 41, me);
                            h = h2::rd<uint32_t>(P(me - 4u), 0);
                        }
                    }
                }
                h2::vcall<uint32_t>(self, 71, h2::rd<uint32_t>(self, 0x82), static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x86)), h);
            }
        } else if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x86)) {
            h2::vcall<uint32_t>(self, 171, 0u, 0u);
            return 0u;
        }
    }
    h2::callThis<uint32_t>(0x004747D0, self, id, A(b));
    return 0u;
}

} // namespace h2::impl
