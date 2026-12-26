// FUN_0048a0f0 -- 0x0048A0F0 -- (action.cpp) when the byte this+0x8E is set and bit 10 of the flags [[this+0x6E]+8]+0x3C is set, return at once (EAX = that dword
// >> 10 with AL inverted). Otherwise: scene = GetSceneCom([g_pSysInterface+0x98]) (0x00422270); ref = 0; scene's slot 34 ("<0x00684EB4>", &ref); g = GeomRefToPtr(ref)
// (0x00424330 on [sys+0x98], the global re-read); g == 0 -> return 0. For each of the this+0xA8 items at this+0xAC (the count is re-read every round): the item's
// slot 33 (g) returns AL: set -> `any` = 1, and if bit 1 of the item's byte +0x84 is set, 0x0048A680(item, 0); then item+0x84 &= ~2; clear -> if bit 1 is clear,
// 0x0048A680(item, 0); then item+0x84 |= 2. At the end (also with no items): any ? 0x00489ED0(this, g) : 0x00489FB0(this, g) (both __thiscall RET 4).
//
//   uint32_t __thiscall FUN_0048a0f0(void* this);              // plain RET, no stack argument
//
// EAX AT THE RETs: the early return: ([[[this+0x6E]+8]+0x3C] >> 10) ^ 0xFF (`shr eax,10 ; not al`); g == 0: 0; else the result of 0x00489ED0 / 0x00489FB0, which the
// original enters with EAX = g (the value it just pushed): called through a naked preload thunk (F48A0F0_CallEax1) so a callee that returns without writing EAX hands g
// back as in the original (callee-EAX rule).
// The jmp at 0x0048A10C skips the 14 filler bytes 0x0048A112..0x0048A11F (never executed, not reproduced: `pad 0048A112(14 bytes, skipped)`).
// Virtual calls: scene's slot 34 (the CCom at [sys+0x98]+0x1C4B returned by GetSceneCom; receiver unknown slot 34 for the wide set; the call shape and the esp-based
// frame of the original need 2 pops) and each item's slot 33 (receiver unknown slot 33 for the wide set; 1 argument). Global 0x006A8C64 (pointer, read twice);
// the ADDRESS 0x00684EB4 is passed. Size 321. Verified in the function lab (tests/lab/FUN_0048a0f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a ; call fn  -- an original __thiscall callee with one stack argument (RET 4), entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall F48A0F0_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0048a0f0(void* self, void* /*edx*/) {
    if (h2::rd<uint8_t>(self, 0x8E) != 0) {
        const uint32_t v = (h2::rd<uint32_t>(h2::rdp(h2::rdp(self, 0x6E), 8), 0x3C) >> 10) ^ 0xFFu;
        if ((v & 1u) == 0) return v;
    }
    void* const scene = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t ref = 0;
    h2::vcall<uint32_t>(scene, 34, h2::gaddr(0x00684EB4), &ref);
    void* const g = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (g == nullptr) return 0;
    const uint32_t gv = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g));
    bool any = false;
    if (h2::rd<uint32_t>(self, 0xA8) != 0) {
        uint32_t i = 0;
        uint8_t* slot = static_cast<uint8_t*>(self) + 0xAC;
        do {
            void* const item = h2::rdp(slot, 0);
            const uint32_t r = h2::vcall<uint32_t>(item, 33, g);
            const uint8_t fl = h2::rd<uint8_t>(item, 0x84);
            uint32_t nv;
            if ((r & 0xFFu) != 0) {
                any = true;
                if (fl & 2u) h2::callThis<uint32_t>(0x0048A680, item, 0u);
                nv = h2::rd<uint32_t>(item, 0x84) & 0xFFFFFFFDu;
            } else {
                if ((fl & 2u) == 0) h2::callThis<uint32_t>(0x0048A680, item, 0u);
                nv = h2::rd<uint32_t>(item, 0x84) | 2u;
            }
            h2::wr<uint32_t>(item, 0x84, nv);
            ++i;
            slot += 4;
        } while (i != h2::rd<uint32_t>(self, 0xA8));
    }
    const uint32_t self32 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (any) return F48A0F0_CallEax1(h2::resolveCall(0x00489ED0), self32, gv, gv);
    return F48A0F0_CallEax1(h2::resolveCall(0x00489FB0), self32, gv, gv);
}

} // namespace h2::impl
