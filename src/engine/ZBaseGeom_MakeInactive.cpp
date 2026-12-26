// ZBaseGeom_MakeInactive -- 0x005BB160 -- zbasegeom.cpp: ZBaseGeom::MakeInactive() (PS2 twin 003C9B80). Takes a geom out of the active world: detach from the rooms' draw
// lists, clear control bit 0x400, tell the extra geom, detach from its dynamic container and free the room list, then make every child of a "group" extra geom inactive too.
//
//   uint32_t __thiscall ZBaseGeom_MakeInactive(void* this);                     // plain RET, no stack argument
//
//   ctl = [this+0x3C]
//   if (ctl bit 10 set) return (ctl >> 10) ^ 0xFF;                                // `shr eax,10 ; not al ; test al,1 ; jz ret`: EAX = that value
//   this->005BAD80(0); this->005BBFA0(0x400, 0);                                   // DetachFromRoomsDrawLists(0), SetControl(0x400, 0)
//   if (x = [this+0x54]) x->vf10(0);                                              // `call [edx+0x28]`, one argument
//   ctl = [this+0x3C] (re-read)
//   if (ctl & 0x40000) {
//     if ([this+0x64] && (uint8_t)ctl) {                                          // DetachFromDynamicContainer, inlined
//       a = [this+0x50] ; if (a) a = [a+0x54] ; a = [a+8] ; s = [a+0x54]          // ([this+0x50] == 0 reads [8]: the original's own page-0 access, not driven)
//       f = s ? [[s+0xC]+0x23] : 0x200002 ; if (!(f & 0x100000)) s = a->005BDA20()
//       for (; s; s = s->vf9()) {                                                  // 0x24
//         if (s->vf115(0x100020) & 0xFF) {                                        // 0x1CC (AL)
//           if (s->vf188() & 0xFF) { s->vf193(this); [this+0x64] = 0; break; }    // 0x2F0 (AL), 0x304
//           if (s->vf189() & 0xFF) break;                                         // 0x2F4 (AL)
//         }
//       }
//     }
//     if (list = this->005BB0F0()) {                                              // FreeRoomList, inlined
//       while ([list+0x1C] (byte)) {
//         r = [list] ; if (this->005BB0F0() && this->005BB0F0()->005BA940(r) & 0xFF) { this->005BB0F0()->005BA8E0(r); r->vf210(this); }   // 0x348
//         this->005BAD80(r);                                                       // removes r from the list (the loop ends through this side effect, rule (z))
//       }
//       [[[[0x006643D8]]+0x98]+4]->vf21(list);                                     // 0x006643D8 is the .rdata import cell holding &g_pSysInterface (0x006A8C64); `call [edx+0x54]`
//       this->005BB120(0);
//     }
//   }
//   e = [this+0x54] ; f = e ? [[e+0xC]+0x23] : 0x200002                          // EAX = f
//   if ((f & 0x100000) && e) for (c = [e+0x50]; c; c = [c+0x60]) EAX = c->MakeInactive();   // recursion through the original address (direct call)
//   return EAX;
//
// EAX: the early exit leaves (ctl >> 10) with AL inverted; the late exit the flag word f, or the EAX of the last recursive call (this function always writes all of EAX).
// The vf115 / vf188 / vf189 / 005BA940 results are tested as AL only (`test al,al`). Dead: the `jbe 0x005BB25E` at +0xF8 follows a `test al,al` on a non-zero AL (it is reached only
// when AL != 0: the `jz` before it on the first pass, the loop's `jnz` after), so ZF = CF = 0 and `xor esi,esi` at +0xFE..+0xFF never runs (cov_waiver).
// Receivers: s is a dynamic container geom (ZGROUP family); slots 188 / 189 / 9 take no argument and 115 / 193 / 210 one, the only counts the original's own stack balance allows
// (every push is consumed by the call right after it, no leftover). Padding: `nop` at 0x005BB1EF (1 byte, executed) and `lea ebx,[ebx]` at 0x005BB2EA (6 bytes, executed):
// not reproduced (C++).
// Verified in the function lab (tests/lab/ZBaseGeom_MakeInactive.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_MakeInactive(void* self, void* /*edx*/) {
    uint32_t ctl = h2::rd<uint32_t>(self, 0x3C);
    if ((ctl >> 10) & 1u) return (ctl >> 10) ^ 0xFFu;
    h2::callThis<uint32_t>(0x005BAD80, self, 0u);
    h2::callThis<uint32_t>(0x005BBFA0, self, 0x400u, 0u);
    if (void* x = h2::rdp(self, 0x54)) h2::vcall<uint32_t>(x, 10, 0u);
    ctl = h2::rd<uint32_t>(self, 0x3C);
    if (ctl & 0x40000u) {
        if (h2::rdp(self, 0x64) != nullptr && (ctl & 0xFFu) != 0) {
            void* a = h2::rdp(self, 0x50);
            if (a) a = h2::rdp(a, 0x54);
            a = h2::rdp(a, 8);
            void* s = h2::rdp(a, 0x54);
            const uint32_t f = s ? h2::rd<uint32_t>(h2::rdp(s, 0xC), 0x23) : 0x200002u;
            if (!(f & 0x100000u)) s = h2::callThis<void*>(0x005BDA20, a);
            while (s) {
                if ((h2::vcall<uint32_t>(s, 115, 0x100020u) & 0xFFu) != 0) {
                    if ((h2::vcall<uint32_t>(s, 188) & 0xFFu) != 0) {
                        h2::vcall<uint32_t>(s, 193, self);
                        h2::wr<uint32_t>(self, 0x64, 0);
                        break;
                    }
                    if ((h2::vcall<uint32_t>(s, 189) & 0xFFu) != 0) break;
                }
                s = h2::vcall<void*>(s, 9);
            }
        }
        if (void* list = h2::callThis<void*>(0x005BB0F0, self)) {
            while (h2::rd<uint8_t>(list, 0x1C) != 0) {
                void* r = h2::rdp(list, 0);
                if (h2::callThis<void*>(0x005BB0F0, self) != nullptr) {
                    void* l2 = h2::callThis<void*>(0x005BB0F0, self);
                    if ((h2::callThis<uint32_t>(0x005BA940, l2, r) & 0xFFu) != 0) {
                        void* l3 = h2::callThis<void*>(0x005BB0F0, self);
                        h2::callThis<uint32_t>(0x005BA8E0, l3, r);
                        h2::vcall<uint32_t>(r, 210, self);
                    }
                }
                h2::callThis<uint32_t>(0x005BAD80, self, r);
            }
            void* sys = h2::gp(h2::g<uint32_t>(0x006643D8));
            void* obj = h2::rdp(h2::rdp(sys, 0x98), 4);
            h2::vcall<uint32_t>(obj, 21, list);
            h2::callThis<uint32_t>(0x005BB120, self, 0u);
        }
    }
    void* e = h2::rdp(self, 0x54);
    uint32_t eax = e ? h2::rd<uint32_t>(h2::rdp(e, 0xC), 0x23) : 0x200002u;
    if ((eax & 0x100000u) && e) {
        for (void* c = h2::rdp(e, 0x50); c; c = h2::rdp(c, 0x60))
            eax = h2::callThis<uint32_t>(0x005BB160, c);
    }
    return eax;
}

} // namespace h2::impl
