// ZSelectNotify_FrameUpdate -- 0x004A1D90 -- per-frame update of a "select notify": finds which entry of the watched object's geometry-ref list (owner = [this+0x6E], list =
// [owner+0x18]) is currently selected, and when the selection changed forwards a message to every geometry in the target's list.
//
//   uint32_t __thiscall ZSelectNotify_FrameUpdate(void* this);   // plain RET, no stack args; EAX = see below
//
//   list = [[this+0x6E]+0x18]                                             (re-read before every use; list vtable: slot 5 = reset, 12 = select-by-index, 18 = rewind, 20 = next)
//   if ([this+0x7E] == 0 && list != 0) {                                  -- look for the first entry that answers vf115(0x80200014) with AL != 0
//       list.vf18(&buf) ; r = list.vf20(&buf) ; i = 0
//       while (buf[0] != 0) { p = 0x00424330([[g]+0x98], r); if (p) { if (AL(p.vf115(0x80200014))) { [this+0x78] = i; break; } ++i; } r = list.vf20(&buf) }
//   }
//   list.vf5() ; sel = list.vf12([this+0x78])
//   if (sel == [this+0x7E]) return sel
//   g = 0x00424330([[g]+0x98], [this+0x72]) ; if (g == 0) return 0
//   if ([g+0x18] == 0) { [this+0x7E] = sel ; return g }
//   [g+0x18].vf18(&buf) ; r = [g+0x18].vf20(&buf)
//   while (buf[0] != 0) { h = 0x00424330(.., r) ; h.vf67(0x20, sel, word [this+0x76], 0) ; r = [g+0x18].vf20(&buf) }       (do-while on buf[0])
//   [this+0x7E] = sel ; return r
//
// 0x00424330 = GeomRefToPtr (__thiscall on [g_pSysInterface 0x006A8C64 + 0x98], one stack arg, RET 4, writes EAX on every path). g_pSysInterface is re-read before each call.
// Slots (slot = offset/4): lists 0x14 -> 5, 0x30 -> 12, 0x48 -> 18, 0x50 -> 20; geometries 0x1CC -> 115, 0x10C -> 67. receiver unknown slots 5/12/18/20/67/115 (no stored vtable is
// visible: the lists are objects reached through pointers; mocks pop 0/4/4/4/16/4 bytes, exactly the pushes of each call).
// EAX at the RET (callers may read it): sel (vf12 result), 0 (g == 0), g (no list) or the last vf20 result. Callee-EAX: vf12 is entered with EAX = [this+0x78]; vf20 with EAX = &buf
// (`lea eax,[esp+0xC]`) except the first vf20 of the second walk, which gets EAX = the list's vtable pointer (`mov eax,[ecx]`); vf115 is entered with EAX = p (only AL is tested). All four
// are called through preload thunks. The two `lea ecx,[ecx]` fillers at 0x004A1DCD and 0x004A1E7D (3 bytes each, executed in the original) are not reproduced.
// Verified in the function lab (tests/lab/ZSelectNotify_FrameUpdate.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push buf ; call [edx+0x50]        (list slot 20, one stack arg)
__declspec(naked) uint32_t __stdcall ZSelectNotify_FU_V20Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x50]
        ret  12
    }
}
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push arg ; call [edx+0x30]        (list slot 12, one stack arg)
__declspec(naked) uint32_t __stdcall ZSelectNotify_FU_V12Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x30]
        ret  12
    }
}
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push 0x80200014 ; call [edx+0x1CC]   (geometry slot 115, one stack arg)
__declspec(naked) uint32_t __stdcall ZSelectNotify_FU_V115Eax(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 0x80200014
        call dword ptr [edx + 0x1CC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSelectNotify_FrameUpdate(void* self, void* /*edx*/) {
    uint32_t buf[3];                                    // the original's `sub esp,0xC`
    uint32_t idx = 0;                                   // edi
    if (h2::rd<uint32_t>(self, 0x7E) == 0) {
        void* list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
        if (list != nullptr) {
            h2::vcall<uint32_t>(list, 18, &buf[0]);
            list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
            uint32_t r = ZSelectNotify_FU_V20Eax(list, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
            if (buf[0] != 0) {
                for (;;) {
                    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                    void* const p = h2::callThis<void*>(0x00424330, eng, r);
                    if (p != nullptr) {
                        const uint32_t ok = ZSelectNotify_FU_V115Eax(p, (uint32_t)(uintptr_t)p);
                        if ((ok & 0xFFu) != 0) { h2::wr<uint32_t>(self, 0x78, idx); break; }
                        ++idx;
                    }
                    list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
                    r = ZSelectNotify_FU_V20Eax(list, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
                    if (buf[0] == 0) break;
                }
            }
        }
    }
    void* list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
    h2::vcall<uint32_t>(list, 5);
    list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
    const uint32_t cur = h2::rd<uint32_t>(self, 0x78);
    const uint32_t sel = ZSelectNotify_FU_V12Eax(list, cur, cur);
    if (sel == h2::rd<uint32_t>(self, 0x7E)) return sel;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
    void* const g = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (g == nullptr) return 0u;
    list = h2::rdp(g, 0x18);
    if (list == nullptr) {
        h2::wr<uint32_t>(self, 0x7E, sel);
        return (uint32_t)(uintptr_t)g;
    }
    h2::vcall<uint32_t>(list, 18, &buf[0]);
    list = h2::rdp(g, 0x18);
    uint32_t r = ZSelectNotify_FU_V20Eax(list, h2::rd<uint32_t>(list, 0), &buf[0]);
    if (buf[0] != 0) {
        do {
            void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const h = h2::callThis<void*>(0x00424330, eng, r);
            const uint32_t w = (uint32_t)h2::rd<uint16_t>(self, 0x76);
            h2::vcall<uint32_t>(h, 67, 0x20u, sel, w, 0u);
            list = h2::rdp(g, 0x18);
            r = ZSelectNotify_FU_V20Eax(list, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
        } while (buf[0] != 0);
    }
    h2::wr<uint32_t>(self, 0x7E, sel);
    return r;
}

} // namespace h2::impl
