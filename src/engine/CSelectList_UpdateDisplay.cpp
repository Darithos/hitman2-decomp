// CSelectList_UpdateDisplay -- 0x00559FF0 -- selectlist.cpp: CSelectList::UpdateDisplay() (PS2 twin name), virtual slot 51 of the CSelectList vtable
// 0x0065CD30 (stored by the constructor at 0x00558DDB; slot 51 = 0x0065CDFC holds this function; no direct caller).
//
//   uint32_t __thiscall CSelectList_UpdateDisplay(CSelectList* this);   // plain RET, no stack argument
//
// What it does (from the asm; the PS2 twin agrees on the shape, its vtable offsets are +4 / +8 off as GCC's two destructor slots predict):
//   if (this[0x124]) { if (this[0x72] (float) < 0.6f) this[0x72] = 0; this->vf22(0x10); this[0x76] = 0; this->vf11(); }
//   n = this[0x9E].vf5() (the embedded LINKREFTAB at +0x9E: Count) -> this[0xDE];
//   the two scroll-bar parts A = this[0xFA], B = this[0xFE] (slot 148, +0x250: (this[0xE2], height)):
//     this[0x127] == 0:                 A, B get height this[0xC6] * this[0x106];
//     this[0x127] && this[0x12B]:       if (n != 0 && n <= this[0x106]) { A gets c6 * (1, 2, 3 or n), B gets c6 * (1, 2, 3 or this[0xDE] (re-read)) }
//                                       this[0x12B] = 0;
//   if (this[0x12C] && !this[0x12E]) {   (scrolling list)
//     the cursor C = this[0x102]: C->vf48(((n > 1 || (n == 1 && this[0x129])) && this[0x12D]) ? 0 : 1) (+0xC0);
//     the scroll counter this[0xDA] steps one row toward 0 per call, moving the first visible row this[0xCE] / the wrap offset this[0xD2];
//     C->vf145(+-4.0f (this[0xCA] bit 1), (float)(this[0xCE] * this[0xC6]) + 4.0f, 0) (+0x244);
//     for (i = 0, y = 0; i < this[0xDE] && i < this[0x106]; ++i, y += this[0xC6]) { item = this[0x86 + 4 i];
//       item->vf149(this->vf53((this[0xD2] + i) % this[0xDE])) (+0x254, +0xD4; the item's vtable read before vf53, as the original);
//       item->vf139(highlighted row ? 0xFFFFFF : 0) (+0x22C); item->vf143(this[0x128] ? 2 : 1) (+0x23C);
//       item->vf145(x, (float)y, 0) with x = this[0x7A] - 14.0f, (float)this[0xE2] - this[0x7A], this[0x7A] - (float)this[0xE2] or 14.0f; item->vf48(0); }
//     the items from i to this[0x106] (re-read) get vf48(1);
//   } else {                              (static list, every second item)
//     for (i = 0, y = 0; i < this[0xDE] && i < this[0x106]; i += 2, y += this[0xC6]) { t = this->vf53(this[0xD6]);
//       *t ? item->vf149(t) : item->vf151() (+0x25C); vf143 / vf145 as above; item->vf139(0); item->vf48(0); }
//     the items from i to this[0x106] get vf48(1);
//   }
//   return this->vf52() (+0xD0).
//
// EAX AT THE RET: the result of this->vf52(), called through a naked thunk that enters it with EAX = this's vtable as the original does (callee-EAX
// rule: the slot may be overridden by a subclass that leaves EAX untouched). this->vf53 is called the same way (EAX = this's vtable, its result is
// an argument of item->vf149 / dereferenced), and this[0x9E].vf5 (EAX = that vtable; its result is stored to this[0xDE]).
// x87: the compare this[0x72] < 0.6f (`fld ; fcomp [0x00645660] ; fnstsw ax ; test ah,5 ; jp`) and every float argument (fild / fadd 4.0f / fsub 14.0f /
// fsub / fsubr) are computed by the original's own x87 instructions in small naked helpers (rule: keep x87); C++ only moves the stored float bits.
// `lea eax,[esi+0x76] ; lea ecx,[esp+0x1C] ; cmp ; je`: the original skips the store when this+0x76 is the address of its own frame slot (a
// self-assignment guard of an inlined `operator=`); an object field never is, so the store is unconditional here (the je is never taken).
// Virtual-call pop counts (rules (az) / (bg)): from the frame, see the test file header. Receivers A, B, C and the items are geometry objects resolved by
// 0x00424330 in the constructor (receiver unknown: any ZGEOM class).
// Verified in the function lab (tests/lab/CSelectList_UpdateDisplay.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// AX = the FPU status word after `fld [s+0x72] ; fcomp [0x00645660] (0.6f)`.
__declspec(naked) uint32_t __fastcall uwo2_Cmp72(const void* /*s*/) {
    __asm {
        fld   dword ptr [ecx + 0x72]
        fcomp dword ptr ds:[0x645660]
        fnstsw ax
        ret
    }
}
// float bits of (float)((x87) v + [0x0063B878] (4.0f)).
__declspec(naked) uint32_t __fastcall uwo2_IntPlus4(int32_t /*v*/) {
    __asm {
        push  ecx
        fild  dword ptr [esp]
        fadd  dword ptr ds:[0x63b878]
        fstp  dword ptr [esp]
        pop   eax
        ret
    }
}
// float bits of (float)v (fild / fstp).
__declspec(naked) uint32_t __fastcall uwo2_IntToF(int32_t /*v*/) {
    __asm {
        push  ecx
        fild  dword ptr [esp]
        fstp  dword ptr [esp]
        pop   eax
        ret
    }
}
// float bits of s[0x7A] - [0x0063B85C] (14.0f).
__declspec(naked) uint32_t __fastcall uwo2_7aMinus14(const void* /*s*/) {
    __asm {
        push  ecx
        fld   dword ptr [ecx + 0x7a]
        fsub  dword ptr ds:[0x63b85c]
        fstp  dword ptr [esp]
        pop   eax
        ret
    }
}
// float bits of (int)s[0xE2] - s[0x7A] (fild / fsub).
__declspec(naked) uint32_t __fastcall uwo2_E2Minus7a(const void* /*s*/) {
    __asm {
        push  ecx
        fild  dword ptr [ecx + 0xe2]
        fsub  dword ptr [ecx + 0x7a]
        fstp  dword ptr [esp]
        pop   eax
        ret
    }
}
// float bits of s[0x7A] - (int)s[0xE2] (fild / fsubr).
__declspec(naked) uint32_t __fastcall uwo2_7aMinusE2(const void* /*s*/) {
    __asm {
        push  ecx
        fild  dword ptr [ecx + 0xe2]
        fsubr dword ptr [ecx + 0x7a]
        fstp  dword ptr [esp]
        pop   eax
        ret
    }
}
// s->vf53(idx) (+0xD4, RET 4) through the vtable `vt`, entered with EAX = vt as in the original.
__declspec(naked) uint32_t __fastcall uwo2_Vf53(const void* /*s*/, uint32_t /*vt*/, uint32_t /*idx*/) {
    __asm {
        push  dword ptr [esp + 4]
        mov   eax, edx
        call  dword ptr [eax + 0xd4]
        ret   4
    }
}
// t->vf5() (+0x14, the embedded LINKREFTAB's Count), entered with EAX = t's vtable as in the original (its result is stored to this[0xDE]).
__declspec(naked) int32_t __fastcall uwo2_Count(const void* /*t*/) {
    __asm {
        mov   eax, dword ptr [ecx]
        call  dword ptr [eax + 0x14]
        ret
    }
}
// s->vf52() (+0xD0, plain RET), entered with EAX = s's vtable as in the original; returns what it leaves in EAX.
__declspec(naked) uint32_t __fastcall uwo2_Vf52(const void* /*s*/) {
    __asm {
        mov   eax, dword ptr [ecx]
        call  dword ptr [eax + 0xd0]
        ret
    }
}

inline void* uwo2_Item(const uint8_t* s, int32_t i) { return h2::rdp(s, 0x86 + 4 * i); }

// item->vf145(x, y, 0) (+0x244).
inline void uwo2_Place(const void* item, uint32_t x, uint32_t y) { h2::vcall<void>(item, 145, x, y, 0u); }

// The per-item placement shared by both loops: item->vf143(sel ? 2 : 1); x by this[0xCA] bit 1 and the selection; item->vf145(x, (float)y, 0).
inline void uwo2_Layout(const uint8_t* s, const void* slot, int32_t y) {
    if (h2::rd<uint8_t>(s, 0x128)) {
        h2::vcall<void>(h2::rdp(slot, 0), 143, 2u);
        const uint32_t fy = uwo2_IntToF(y);
        const void* it = h2::rdp(slot, 0);
        const uint32_t fx = (h2::rd<uint8_t>(s, 0xCA) & 2) ? uwo2_7aMinus14(s) : uwo2_E2Minus7a(s);
        uwo2_Place(it, fx, fy);
    } else {
        h2::vcall<void>(h2::rdp(slot, 0), 143, 1u);
        const uint32_t fy = uwo2_IntToF(y);
        const void* it = h2::rdp(slot, 0);
        const uint32_t fx = (h2::rd<uint8_t>(s, 0xCA) & 2) ? uwo2_7aMinusE2(s) : 0x41600000u;   // 14.0f
        uwo2_Place(it, fx, fy);
    }
}
} // namespace

uint32_t __fastcall CSelectList_UpdateDisplay(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);

    if (h2::rd<uint8_t>(s, 0x124)) {
        const uint32_t c = (uwo2_Cmp72(s) >> 8) & 5;          // C0 | C2: 1 = below, 0 = above, 5 = unordered
        if (c == 1 || c == 4) h2::wr<uint32_t>(s, 0x72, 0);   // `jp` skips the store for 0 and 5
        h2::vcall<void>(s, 22, 0x10u);
        h2::wr<uint32_t>(s, 0x76, 0);
        h2::vcall<void>(s, 11);
    }
    const int32_t n = uwo2_Count(s + 0x9E);
    h2::wr<int32_t>(s, 0xDE, n);

    const uint8_t f127 = h2::rd<uint8_t>(s, 0x127);
    if (f127 == 0) {
        h2::vcall<void>(h2::rdp(s, 0xFA), 148, h2::rd<uint32_t>(s, 0xE2), h2::rd<uint32_t>(s, 0xC6) * h2::rd<uint32_t>(s, 0x106));
        h2::vcall<void>(h2::rdp(s, 0xFE), 148, h2::rd<uint32_t>(s, 0xE2), h2::rd<uint32_t>(s, 0xC6) * h2::rd<uint32_t>(s, 0x106));
    } else if (h2::rd<uint8_t>(s, 0x12B)) {
        if (n != 0 && n <= h2::rd<int32_t>(s, 0x106)) {
            uint32_t hb;
            switch (n) {
                case 1:
                    h2::vcall<void>(h2::rdp(s, 0xFA), 148, h2::rd<uint32_t>(s, 0xE2), h2::rd<uint32_t>(s, 0xC6));
                    hb = h2::rd<uint32_t>(s, 0xC6);
                    break;
                case 2:
                    h2::vcall<void>(h2::rdp(s, 0xFA), 148, h2::rd<uint32_t>(s, 0xE2), h2::rd<uint32_t>(s, 0xC6) * 2u);
                    hb = h2::rd<uint32_t>(s, 0xC6) * 2u;
                    break;
                case 3:
                    h2::vcall<void>(h2::rdp(s, 0xFA), 148, h2::rd<uint32_t>(s, 0xE2), h2::rd<uint32_t>(s, 0xC6) * 3u);
                    hb = h2::rd<uint32_t>(s, 0xC6) * 3u;
                    break;
                default:
                    h2::vcall<void>(h2::rdp(s, 0xFA), 148, h2::rd<uint32_t>(s, 0xE2), h2::rd<uint32_t>(s, 0xC6) * (uint32_t)n);
                    hb = h2::rd<uint32_t>(s, 0xC6) * h2::rd<uint32_t>(s, 0xDE);
                    break;
            }
            h2::vcall<void>(h2::rdp(s, 0xFE), 148, h2::rd<uint32_t>(s, 0xE2), hb);
        }
        h2::wr<uint8_t>(s, 0x12B, 0);
    }

    int32_t i = 0;
    int32_t y = 0;                                             // [esp+0x10]: the row's y position
    if (h2::rd<uint8_t>(s, 0x12C) && !h2::rd<uint8_t>(s, 0x12E)) {
        const int32_t de = h2::rd<int32_t>(s, 0xDE);
        const bool multi = de > 1 || (de == 1 && h2::rd<uint8_t>(s, 0x129));
        h2::vcall<void>(h2::rdp(s, 0x102), 48, (multi && h2::rd<uint8_t>(s, 0x12D)) ? 0u : 1u);

        const int32_t da = h2::rd<int32_t>(s, 0xDA);
        if (da > 0) {                                          // scroll one row up
            const int32_t ce = h2::rd<int32_t>(s, 0xCE);
            if (ce != 0) h2::wr<int32_t>(s, 0xCE, ce - 1);
            else {
                const int32_t d2 = h2::rd<int32_t>(s, 0xD2);
                h2::wr<int32_t>(s, 0xD2, d2 != 0 ? d2 - 1 : h2::rd<int32_t>(s, 0xDE) - 1);
            }
            h2::wr<int32_t>(s, 0xDA, da - 1);
        }
        const int32_t da2 = h2::rd<int32_t>(s, 0xDA);
        if (da2 < 0) {                                         // scroll one row down
            const int32_t last = h2::rd<int32_t>(s, 0x106) - 1;
            const int32_t ce = h2::rd<int32_t>(s, 0xCE);
            if (ce == last) {
                const int32_t lastw = h2::rd<int32_t>(s, 0xDE) - 1;
                const int32_t d2 = h2::rd<int32_t>(s, 0xD2);
                h2::wr<int32_t>(s, 0xD2, d2 == lastw ? 0 : d2 + 1);
            } else {
                h2::wr<int32_t>(s, 0xCE, ce + 1);
            }
            h2::wr<int32_t>(s, 0xDA, da2 + 1);
        }
        {
            const uint8_t ca = h2::rd<uint8_t>(s, 0xCA);
            const int32_t row = (int32_t)(h2::rd<uint32_t>(s, 0xCE) * h2::rd<uint32_t>(s, 0xC6));
            const void* cur = h2::rdp(s, 0x102);
            const uint32_t fy = uwo2_IntPlus4(row);
            uwo2_Place(cur, (ca & 2) ? 0xC0800000u : 0x40800000u, fy);   // -4.0f / 4.0f
        }

        int32_t cnt = h2::rd<int32_t>(s, 0xDE);
        for (; i < cnt; ) {
            if (i >= h2::rd<int32_t>(s, 0x106)) return uwo2_Vf52(s);
            const uint8_t* slot = s + 0x86 + 4 * i;
            const uint32_t itVt = h2::rd<uint32_t>(h2::rdp(slot, 0), 0);
            const uint32_t thisVt = h2::rd<uint32_t>(s, 0);
            const int32_t idx = (int32_t)(h2::rd<uint32_t>(s, 0xD2) + (uint32_t)i) % cnt;
            const uint32_t t = uwo2_Vf53(s, thisVt, (uint32_t)idx);
            reinterpret_cast<void(__thiscall*)(const void*, uint32_t)>(h2::rd<uint32_t>((const void*)(uintptr_t)itVt, 0x254))(h2::rdp(slot, 0), t);
            uint32_t color = 0;
            if (h2::rd<uint8_t>(s, 0x12D)) {
                const int32_t de2 = h2::rd<int32_t>(s, 0xDE);
                if (de2 > 1 || (de2 == 1 && h2::rd<uint8_t>(s, 0x129))) {
                    if (h2::rd<int32_t>(s, 0xD6) == (int32_t)(h2::rd<uint32_t>(s, 0xD2) + (uint32_t)i) % de2) color = 0xFFFFFF;
                }
            }
            h2::vcall<void>(h2::rdp(slot, 0), 139, color);
            uwo2_Layout(s, slot, y);
            h2::vcall<void>(h2::rdp(slot, 0), 48, 0u);
            y = (int32_t)((uint32_t)y + h2::rd<uint32_t>(s, 0xC6));
            cnt = h2::rd<int32_t>(s, 0xDE);
            ++i;
        }
    } else {
        for (; i < h2::rd<int32_t>(s, 0xDE); i += 2) {
            if (i >= h2::rd<int32_t>(s, 0x106)) return uwo2_Vf52(s);
            const uint8_t* slot = s + 0x86 + 4 * i;
            const uint8_t* t = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(uwo2_Vf53(s, h2::rd<uint32_t>(s, 0), h2::rd<uint32_t>(s, 0xD6))));
            if (*t == 0) h2::vcall<void>(h2::rdp(slot, 0), 151);
            else h2::vcall<void>(h2::rdp(slot, 0), 149, (uint32_t)(uintptr_t)t);
            uwo2_Layout(s, slot, y);
            h2::vcall<void>(h2::rdp(slot, 0), 139, 0u);
            h2::vcall<void>(h2::rdp(slot, 0), 48, 0u);
            y = (int32_t)((uint32_t)y + h2::rd<uint32_t>(s, 0xC6));
        }
    }
    for (; i < h2::rd<int32_t>(s, 0x106); ++i) h2::vcall<void>(uwo2_Item(s, i), 48, 1u);
    return uwo2_Vf52(s);
}

} // namespace h2::impl
