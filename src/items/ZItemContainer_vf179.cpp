// ZItemContainer vtable slot 179 -- 0x00479050 -- open/close the container: (re)label and enable/disable the contained items, then hand on to ZItem 0x00473D00.
//
//   uint32_t __thiscall ZItemContainer_vf179(ZItemContainer* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = 0x00473D00(this, a1, a2, a3)
//
// a1 == 0 ("open"):
//   if (this->0x8C == 0) { this->0x8C = 1; lst = this->vf177()->vf193();                        (both no-arg vcalls; lst may be 0)
//     if (lst) { lst->vf18(&it); cur = lst->vf20(&it);                                           (it = 12-byte iterator at frame +0x10, followed by the 0x30-byte text buffer)
//       while (it.0 != 0) {                                                                      (do/while after the first test)
//         obj = 0x00424330(sys->0x98, cur);   w = 0x00473F60(this, 0xF);
//         s1 = sys->0x98->0xAE0->vf0(0x0068734C, 0x0068759C);                                   (string table: thiscall, 2 args, pops 8 -- inferred from the stack balance)
//         s2 = sys->0x98->0xAE0->vf0(0x00687368, obj->4 ? obj->4 : 0x00684A94);
//         F = sys->vf64();  F->vtbl[66](F, buf, s1, s2);                                          (__cdecl, caller pops 16; ECX = F's vtable at the call)
//         if (w) { w->vf43(buf, buf, 7, 0, 0, 0x96, 0, cur); 0x0048A960(w); }
//         cur = lst->vf20(&it); } } }
//   L = this->0x88: if (L) { L->vf18(&it); cur = this->0x88->vf20(&it); while (it.0) { 0x00424330(sys->0x98, cur)->vf181(1); cur = this->0x88->vf20(&it); } }
// a1 != 0 ("close"):
//   this->0x8C = 0; while ((w = 0x00473F60(this, 7)) != 0) { w->vf43(&0x006A537C, &0x006A537C, 0xF, 0, 0, 0x96, 0, 0); 0x0048A970(w); }
//   the same this->0x88 loop with vf181(0)
// return 0x00473D00(this, a1, a2, a3);
//
// g_pSysInterface (0x006A8C64) is re-read for every use exactly where the original reloads it (4x per item in the open loop, once per item in the 0x88 loops).
// EAX (R1): the result of 0x00473D00, which writes EAX on every path (`mov eax,[esp+0x10]` = its old this->0x64 before each of its RETs; tools: decomp/lab/00473D00.asm), so a plain
// callThis returns the original's EAX. No other call result reaches EAX.
// R2: the iterator (frame +0x10..+0x1C) and the text buffer (+0x1C..+0x4C, the end of the 0x44-byte frame) are one contiguous local struct of the original's sizes.
// Callee pops: 0x00424330 (`mov ecx,[ecx+4]; jmp 0x00428470`, RET 4), 0x00473F60 RET 4, 0x0048A960/0x0048A970 RET 0, 0x00473D00 RET 0xC (read); vf18/vf20/vf181 one arg, vf43 eight
// args, vf177/vf193/vf64 none (from the pushes, the callers do not clean up); the string-table vf0 pops 8 (inferred: otherwise the loop's stack would drift).
// Verified in the function lab (tests/lab/ZItemContainer_vf179.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
struct ZItemContainer_vf179_Frame {
    uint32_t it[3];      // frame +0x10
    uint8_t  buf[0x30];  // frame +0x1C .. +0x4C
};
// eax = F ; ecx = [F] ; push s2 ; push s1 ; push buf ; push F ; call [ecx+0x108] ; add esp,16
__declspec(naked) void __stdcall ZItemContainer_vf179_Fmt(void* /*F*/, void* /*buf*/, uint32_t /*s1*/, uint32_t /*s2*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [eax]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        call dword ptr [ecx + 108h]
        add  esp, 16
        ret  16
    }
}
void ZItemContainer_vf179_Enable(void* self, ZItemContainer_vf179_Frame& f, uint32_t flag) {
    if (h2::rdp(self, 0x88) == nullptr) return;
    h2::vcall<void>(h2::rdp(self, 0x88), 18, static_cast<void*>(f.it));
    uint32_t cur = h2::vcall<uint32_t>(h2::rdp(self, 0x88), 20, static_cast<void*>(f.it));
    if (f.it[0] == 0u) return;
    do {
        void* const o = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), cur);
        h2::vcall<void>(o, 181, flag);
        cur = h2::vcall<uint32_t>(h2::rdp(self, 0x88), 20, static_cast<void*>(f.it));
    } while (f.it[0] != 0u);
}
} // namespace

uint32_t __fastcall ZItemContainer_vf179(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    ZItemContainer_vf179_Frame f;
    if (a1 == 0u) {
        if (h2::rd<uint8_t>(self, 0x8C) == 0u) {
            h2::wr<uint8_t>(self, 0x8C, 1u);
            void* const x = h2::vcall<void*>(self, 177);
            void* const lst = h2::vcall<void*>(x, 193);
            if (lst != nullptr) {
                h2::vcall<void>(lst, 18, static_cast<void*>(f.it));
                uint32_t cur = h2::vcall<uint32_t>(lst, 20, static_cast<void*>(f.it));
                if (f.it[0] != 0u) {
                    do {
                        void* const obj = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), cur);
                        void* const w = h2::callThis<void*>(0x00473F60, self, 0xFu);
                        const uint32_t s1 = h2::vcall<uint32_t>(h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAE0), 0, 0x0068734Cu, 0x0068759Cu);
                        uint32_t nm = h2::rd<uint32_t>(obj, 4);
                        if (nm == 0u) nm = 0x00684A94u;
                        const uint32_t s2 = h2::vcall<uint32_t>(h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAE0), 0, 0x00687368u, nm);
                        void* const F = h2::vcall<void*>(h2::gp(0x006A8C64), 64);
                        ZItemContainer_vf179_Fmt(F, f.buf, s1, s2);
                        if (w != nullptr) {
                            h2::vcall<void>(w, 43, static_cast<void*>(f.buf), static_cast<void*>(f.buf), 7u, 0u, 0u, 0x96u, 0u, cur);
                            h2::callThis<void>(0x0048A960, w);
                        }
                        cur = h2::vcall<uint32_t>(lst, 20, static_cast<void*>(f.it));
                    } while (f.it[0] != 0u);
                }
            }
        }
        ZItemContainer_vf179_Enable(self, f, 1u);
    } else {
        h2::wr<uint8_t>(self, 0x8C, 0u);
        void* w;
        while ((w = h2::callThis<void*>(0x00473F60, self, 7u)) != nullptr) {
            h2::vcall<void>(w, 43, h2::gaddr(0x006A537C), h2::gaddr(0x006A537C), 0xFu, 0u, 0u, 0x96u, 0u, 0u);
            h2::callThis<void>(0x0048A970, w);
        }
        ZItemContainer_vf179_Enable(self, f, 0u);
    }
    return h2::callThis<uint32_t>(0x00473D00, self, a1, a2, a3);
}

} // namespace h2::impl
