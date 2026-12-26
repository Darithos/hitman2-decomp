// CCreditsMenu_OnWindowOpen -- 0x00550DB0 -- optionsmenu.cpp, CCreditsMenu::OnWindowOpen(a1, a2): clears the dword this+0xA5; the first time (byte this+0xA4 clear, then set) it
// walks the geoms of the window list L = this[+0x6E] (first = L[+8], next = L.vf21(&it), slot 21 = [vtbl+0x54], RET 4) and for each one named "ScrollText" (0x005BDED0 = the
// geom name, strcmp 0x00619070 == 0) hands the scroll text E = it[+0x54] the text object: E.vf149(F.vf0("AllLevels/Interface", "CreditsText")) with F = [[sys+0x98]+0xAE0]
// (slot 0 = [vtbl+0], RET 8; slot 149 = [vtbl+0x254], RET 4). Then it walks the list again and for each geom derived from 0x0010003B (0x005BDB40, AL) starts its scroller
// S = it[+0x54] (stored in this+0xA9): S.vf48(0), S.vf212(0, 1), S.vf218(3000), this[+0x9C] = S.vf217(), S.vf212(-221.0f (0xC35D0000), 1) (slots 48 / 212 / 218 / 217 =
// [vtbl+0xC0 / +0x350 / +0x368 / +0x364]). Finally this[+0xA0] = sys[+0x28] (skipped only if the two were the same address) and the base CMenuWindow::OnWindowOpen
// 0x0054C220(this, a1, a2) (RET 8). The PS2 twin (CCreditsMenu::OnWindowOpen) has the same call shapes.
//
//   uint32_t __thiscall CCreditsMenu_OnWindowOpen(void* this, uint32_t a1, uint32_t a2);   // RET 8
//   EAX: bits 8..31 of the EAX that 0x0054C220 leaves (entered with EAX = a2, preload thunk), AL = 0 (`xor al,al`).
// Callee-EAX: 0x0054C220 is entered with EAX = a2 like the original (naked preload thunk), S.vf217 (stored into this+0x9C) is entered with EAX = S's vtable pointer (naked thunk).
// Slots: receivers unknown (no vtable stored here); every call pops as pushed: the original reads its own arguments ESP-relative after both loops ([esp+0x10] / [esp+0x14]), so a
// receiver popping a different count would break the original itself; the slot 149 / 212 / 218 / 217 mixed-pop candidates of the prep (ZFONT / ZExtCharObj, ZScrollbar / ZSlider,
// CHM2ButtonCustom / ZScrollArea, ZItemWeapon / ZItemContainer) therefore cannot reach these sites with another count. Global: g_pSysInterface 0x006A8C64 (read at each use).
// Verified in the function lab (tests/lab/CCreditsMenu_OnWindowOpen.cpp). Not hooked into the game. Size 351.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CCreditsMenu_OnWindowOpen_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// S.vf217() entered with EAX = S's vtable pointer (as the original: `mov eax,[ecx] ; call [eax+0x364]`).
__declspec(naked) uint32_t __fastcall CCreditsMenu_OnWindowOpen_V217(void* /*s*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        jmp  dword ptr [eax + 0x364]
    }
}
// __stdcall(self, a1, a2): 0x0054C220(self, a1, a2) entered with EAX = a2 (the original's EAX at the call); returns its EAX.
__declspec(naked) uint32_t __stdcall CCreditsMenu_OnWindowOpen_Base(void* /*self*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push 0x0054C220
        call CCreditsMenu_OnWindowOpen_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        push eax
        push dword ptr [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CCreditsMenu_OnWindowOpen(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 0xA5, 0u);
    if (h2::rd<uint8_t>(self, 0xA4) == 0) {
        h2::wr<uint8_t>(self, 0xA4, 1);
        void* it = h2::rdp(h2::rdp(self, 0x6E), 8);
        while (it != nullptr) {
            const char* name = h2::callThis<const char*>(0x005BDED0, it);
            if (h2::callCdecl<int>(0x00619070, name, h2::gaddr(0x00692DA8)) == 0) {      // "ScrollText"
                void* sys = h2::gp(0x006A8C64);
                void* e = h2::rdp(it, 0x54);
                void* f = h2::rdp(h2::rdp(sys, 0x98), 0xAE0);
                const uint32_t txt = h2::vcall<uint32_t>(f, 0, h2::gaddr(0x00690B94), h2::gaddr(0x00692D9C));   // "AllLevels/Interface", "CreditsText"
                h2::vcall<uint32_t>(e, 149, txt);
            }
            void* next = it;                                                               // the iterator local holds the current geom
            h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 21, &next);
            it = next;
        }
    }
    void* it = h2::rdp(h2::rdp(self, 0x6E), 8);
    while (it != nullptr) {
        if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BDB40, it, 0x0010003Bu)) != 0) {
            void* s = h2::rdp(it, 0x54);
            h2::wr<uint32_t>(self, 0xA9, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)));
            h2::vcall<uint32_t>(s, 48, 0u);
            h2::vcall<uint32_t>(h2::rdp(self, 0xA9), 212, 0u, 1u);
            h2::vcall<uint32_t>(h2::rdp(self, 0xA9), 218, 0xBB8u);
            const uint32_t v = CCreditsMenu_OnWindowOpen_V217(h2::rdp(self, 0xA9));
            void* s2 = h2::rdp(self, 0xA9);
            h2::wr<uint32_t>(self, 0x9C, v);
            h2::vcall<uint32_t>(s2, 212, 0xC35D0000u, 1u);
        }
        void* next = it;                                                               // the iterator local holds the current geom
        h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 21, &next);
        it = next;
    }
    uint8_t* src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x28;
    uint8_t* dst = static_cast<uint8_t*>(self) + 0xA0;
    if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
    return CCreditsMenu_OnWindowOpen_Base(self, a1, a2) & 0xFFFFFF00u;
}

} // namespace h2::impl
