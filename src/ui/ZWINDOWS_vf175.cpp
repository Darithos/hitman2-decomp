// ZWINDOWS vtable slot 175 -- 0x004BD670 -- per-frame key auto-repeat timers: for each of 262 keys (256 keyboard-state bytes + 6 key codes polled through the input device) advance or
// fire the repeat timer this->0x1D8[i].
//
//   uint32_t __thiscall ZWINDOWS_vf175(ZWINDOWS* this);    // RET (no stack argument); EAX = 262 (the final loop counter `inc eax`), always
//
//   sys = [0x006A8C64];  step = (float bits) sys->0x2C;                   // `mov ecx,[eax+0x2c]`: kept in a local and added with FADD at the end of every pressed key
//   for (i = 0, ebx = 0x68A5F8; ebx != 0x68AE28; ++i, ebx += 8) {         // 256 + 6 entries; the first 256 `ebx` values are only compared (< 0x68ADF8), never dereferenced
//       sys = [0x006A8C64];                                               // re-read at the top of every pass after the first
//       pressed = (i < 256) ? (byte)sys[5*i + 0x808] >> 7                 // `mov al,[edx+eax+0x808]; shr al,7`
//                           : sys->0x1704->slot14(key = *(uint32_t*)ebx, 0) & 0xFF;      // 0x38; ebx = 0x68ADF8 + 8*(i-256): a .data table of key codes (dwords)
//       t = &this->0x1D8[i];
//       if (pressed) {
//           if (*t == C1) { this->slot176(4, i, {0, this->0x64}); }       // C1 = [0x63B7F0]; FCOMP + `test ah,0x44; jp` = "not equal / unordered" -> next branch
//           else if (*t > C2) { *t = *t - C3; this->slot176(8, i, {0, this->0x64}); }      // C2 = [0x64FF3C] (`test ah,0x41; jnz` skips <=, unordered); C3 = [0x64FF38]
//           *t = step + *t;                                               // FLD step; FADD [t]; FSTP [t]  (all three paths that reach 0x4BD74F)
//       } else if (*t != C1) { this->slot176(0x10, i, {0, this->0x64}); *t = 0; }
//   }
//   return 262;
//
// The by-value structs: slot 176 (0x2C0) receives (a=4|8|0x10, i, 0, this->0x64) as four stack dwords (`push eax; push ecx; mov ecx,esp; push 0; call 0x4BE970` builds {0, this->0x64};
// 0x4BE970 is `mov eax,ecx; mov ecx,[esp+4]; mov [eax],ecx; ret 4`; the second struct is {i}); the callee pops 16 bytes. The result is ignored (EAX is reloaded).
// EAX AT THE RET: 262 (`mov eax,[esp+0x10]; inc eax` at the end of the last pass). x87: the compares only branch (NaN/unordered handled as in the original: equal is the only "JNP"),
// the FSUB and FADD are done in __asm in the original's operation order (NaN propagation, precision control). The status word never reaches EAX.
// CALLEE-EAX: slot 14 is called through a loaded pointer with ECX/EAX/EDX preloaded (only AL is tested, but a callee that leaves AL alone returns the entry EAX = the vtable pointer).
// Globals: 0x006A8C64 (pointer, re-read each pass); the key-code table 0x0068ADF8 (6 dwords, 8 bytes apart) is read through h2::g; the constants are .rdata.
// Verified in the function lab (tests/lab/ZWINDOWS_vf175.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push b ; push a ; call fn   (callee RET 8; a is the first argument)
__declspec(naked) uint32_t __stdcall ZWINDOWS_vf175_V2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a, uint32_t b) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// *t = *t - [0x64FF38]   (FLD / FSUB m32 / FSTP, like the original)
inline void FSubStore(void* t) {
    __asm {
        mov  edx, t
        fld  dword ptr [edx]
        fsub dword ptr ds:[0x0064FF38]
        fstp dword ptr [edx]
    }
}
// *t = step + *t   (FLD step; FADD [t]; FSTP [t])
inline void FAddStore(void* t, const uint32_t* step) {
    __asm {
        mov  edx, t
        mov  eax, step
        fld  dword ptr [eax]
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZWINDOWS_vf175(void* self, void* /*edx*/) {
    const void* sys = h2::gp(0x006A8C64);
    const uint32_t step = h2::rd<uint32_t>(sys, 0x2C);
    for (uint32_t i = 0; i < 262u; ++i) {
        if (i != 0u) sys = h2::gp(0x006A8C64);
        bool pressed;
        if (i < 256u) {
            const uint8_t b = h2::rd<uint8_t>(sys, 5u * i + 0x808u);
            pressed = (static_cast<uint8_t>(b >> 7) != 0u);
        } else {
            const uint32_t o = h2::rd<uint32_t>(sys, 0x1704);
            const uint32_t key = h2::g<uint32_t>(0x0068ADF8u + 8u * (i - 256u));
            const uint32_t vt = h2::rd<uint32_t>(PP(o), 0);
            const uint32_t r = ZWINDOWS_vf175_V2(h2::rd<uint32_t>(PP(vt), 0x38), o, vt, vt, key, 0u);
            pressed = ((r & 0xFFu) != 0u);
        }
        uint8_t* const t = static_cast<uint8_t*>(self) + 0x1D8u + 4u * i;
        if (pressed) {
            const float v = h2::rd<float>(t, 0);
            if (v == h2::g<float>(0x0063B7F0)) {
                h2::vcall<uint32_t>(self, 176, 4u, i, 0u, h2::rd<uint32_t>(self, 0x64));
            } else if (h2::rd<float>(t, 0) > h2::g<float>(0x0064FF3C)) {
                FSubStore(t);
                h2::vcall<uint32_t>(self, 176, 8u, i, 0u, h2::rd<uint32_t>(self, 0x64));
            }
            FAddStore(t, &step);
        } else {
            const float v = h2::rd<float>(t, 0);
            if (!(v == h2::g<float>(0x0063B7F0))) {
                h2::vcall<uint32_t>(self, 176, 0x10u, i, 0u, h2::rd<uint32_t>(self, 0x64));
                h2::wr<uint32_t>(t, 0, 0u);
            }
        }
    }
    return 262u;
}

} // namespace h2::impl
