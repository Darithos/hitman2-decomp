// FUN_00411fd0 -- 0x00411FD0 -- sysinputhaptics.cpp: copy three haptic / rumble enable bytes of the current device record into flag bits of the system interface.
//
//   uint32_t __thiscall FUN_00411fd0(void* this);              // plain RET, no stack arguments (caller FUN_00411f00 0x00411F55: `mov ecx,esi ; call`; it ignores EAX)
//
//   s = g_pSysInterface (0x006A8C64, read once into EAX);  if s->byte[0x62] == 0: return s                 (EAX = the pointer)
//   r = this->vf13()  (`call [edx+0x34]`, EAX = s at the call);  if (r & 0xFF): return r                   (EAX = whatever the slot left: preload thunk, see below)
//   d = 0x00410840(this, 0)  (__thiscall RET 4: the device record or 0);  if d == 0: return 0
//   d->byte[0xC] set: 0x80D |= 0x80, 0x8D5 &= 0x7F, 0x80D |= 0x20, 0x11F9 |= 0x80, 0x11F4 &= 0x7F, 0x11F9 |= 0x20   else 0x80D, 0x11F9 &= 0x7F then &= 0xDF; 0x8D5, 0x11F4 &= 0x7F
//   d->byte[0xD] set: the same on 0x812 / 0x11FE (with 0x8D5 / 0x11F4 &= 0x7F)                                else 0x812 &= 0x7F, 0x11FE &= 0x7F
//   d->byte[0xE] set: the same on 0x81C / 0x1203 (with 0x8D5 / 0x11F4 &= 0x7F), return s (last load of the global)
//                else 0x81C, 0x1203 &= 0x7F then &= 0xDF, return (d & 0xFFFFFF00) | 0xDF   (`mov al,0xdf` at 0x0041200C is never overwritten on this path)
//   Every byte read-modify-write goes through a fresh load of g_pSysInterface, as the original does (except the 0x812 access, which uses the load at 0x004120AE).
//
// Callee-EAX: the slot-13 call's EAX is returned when its AL is non-zero; the receiver's class is not known (no vtable holds this function; `this` is the haptics
// object of sysinputhaptics.cpp), so the call goes through a naked thunk that enters it with EAX = s, as the original does (receiver unknown slot 13, no stack arguments).
// 0x00410840 writes EAX on every path (`xor eax,eax` or after `mov eax,[ecx]`): no preload needed.
// Verified in the function lab (tests/lab/FUN_00411fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,self ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x34]   (slot 13, __thiscall, no stack arguments)
__declspec(naked) uint32_t __stdcall FUN_00411fd0_Vf13Eax(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 34h]
        ret  8
    }
}
inline void Or8(uint32_t off, uint8_t v) { void* s = h2::gp(0x006A8C64); h2::wr<uint8_t>(s, off, static_cast<uint8_t>(h2::rd<uint8_t>(s, off) | v)); }
inline void And8(uint32_t off, uint8_t v) { void* s = h2::gp(0x006A8C64); h2::wr<uint8_t>(s, off, static_cast<uint8_t>(h2::rd<uint8_t>(s, off) & v)); }
} // namespace

uint32_t __fastcall FUN_00411fd0(void* self, void* /*edx*/) {
    void* s = h2::gp(0x006A8C64);
    if (h2::rd<uint8_t>(s, 0x62) == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s));
    const uint32_t r = FUN_00411fd0_Vf13Eax(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)));
    if ((r & 0xFFu) != 0) return r;
    const uint32_t d = h2::callThis<uint32_t>(0x00410840, self, 0u);
    if (d == 0) return 0u;
    const void* dev = reinterpret_cast<const void*>(static_cast<uintptr_t>(d));

    if (h2::rd<uint8_t>(dev, 0xC) != 0) {
        Or8(0x80D, 0x80); And8(0x8D5, 0x7F); Or8(0x80D, 0x20);
        Or8(0x11F9, 0x80); And8(0x11F4, 0x7F); Or8(0x11F9, 0x20);
    } else {
        And8(0x80D, 0x7F); And8(0x80D, 0xDF);
        And8(0x11F9, 0x7F); And8(0x11F9, 0xDF);
        And8(0x8D5, 0x7F); And8(0x11F4, 0x7F);
    }

    const uint8_t d13 = h2::rd<uint8_t>(dev, 0xD);
    void* s2 = h2::gp(0x006A8C64);                                 // 0x004120AE: loaded before the branch, used for the first 0x812 access
    if (d13 != 0) {
        h2::wr<uint8_t>(s2, 0x812, static_cast<uint8_t>(h2::rd<uint8_t>(s2, 0x812) | 0x80));
        And8(0x8D5, 0x7F); Or8(0x812, 0x20);
        Or8(0x11FE, 0x80); And8(0x11F4, 0x7F); Or8(0x11FE, 0x20);
    } else {
        h2::wr<uint8_t>(s2, 0x812, static_cast<uint8_t>(h2::rd<uint8_t>(s2, 0x812) & 0x7F));
        And8(0x11FE, 0x7F);
    }

    if (h2::rd<uint8_t>(dev, 0xE) != 0) {
        Or8(0x81C, 0x80); Or8(0x81C, 0x20); And8(0x8D5, 0x7F);
        Or8(0x1203, 0x80); Or8(0x1203, 0x20);
        void* s3 = h2::gp(0x006A8C64);
        h2::wr<uint8_t>(s3, 0x11F4, static_cast<uint8_t>(h2::rd<uint8_t>(s3, 0x11F4) & 0x7F));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s3));
    }
    And8(0x81C, 0x7F); And8(0x81C, 0xDF);
    And8(0x1203, 0x7F); And8(0x1203, 0xDF);
    return (d & 0xFFFFFF00u) | 0xDFu;
}

} // namespace h2::impl
