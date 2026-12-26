// FUN_005f1430 -- 0x005F1430 -- sound object start-up: copy two NUL-terminated strings between global buffers, ask vf3 whether to go on, and if so reset two globals and call vf43 (sound.cpp).
//
//   uint32_t __thiscall FUN_005f1430(void* this);      // plain RET, no stack argument; EAX = vf3's result when its AL is 0, else (vf43's result & 0xFFFFFF00) | 1
//
//   i = 0; do { c = byte[0x0069CE74 + i]; byte[0x006CD0B4 + i] = c; ++i; } while (c != 0);       // copy including the terminator
//   i = 0; do { c = byte[0x0069CD74 + i]; byte[0x006CD074 + i] = c; ++i; } while (c != 0);       // second copy (may overwrite the tail of the first when longer than 0x40)
//   r = this.vf3();                                     // call [vtbl+0x0C], thiscall, no argument; EAX at the call = the vtable pointer ([this])
//   if ((r & 0xFF) == 0) return r;                      // `test al,al ; jnz` ... `pop esi ; ret`: EAX untouched = the callee's full EAX
//   byte[0x006CD138] = 0;  dword[0x006CD134] = 0x20;
//   r2 = this.vf43();                                   // call [vtbl+0xAC]; EAX at the call = r (vf3's result, AL != 0)
//   return (r2 & 0xFFFFFF00) | 1;                       // `mov al,1`
//
// Both virtual calls go through naked thunks entering the callee with the original's EAX (callee-EAX rule). The slots are read from this's own vtable (the class stores its vtable in the
// constructor; not identified here, receiver slots 3 and 43 taken as written). Globals: reads 0x0069CE74.. / 0x0069CD74.. (string sources), writes 0x006CD0B4.. / 0x006CD074.. (copies),
// 0x006CD134 (dword), 0x006CD138 (byte); all declared in the lab test. Verified in the function lab (tests/lab/FUN_005f1430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; call [eax+0x0C] ; ret 4        (EAX = the vtable pointer)
__declspec(naked) uint32_t __stdcall F5f1430_Call3(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x0C]
        ret  4
    }
}
// mov ecx,[esp+4] ; mov eax,[esp+8] ; mov edx,[ecx] ; call [edx+0xAC] ; ret 8       (EAX = the earlier vf3 result)
__declspec(naked) uint32_t __stdcall F5f1430_Call43(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0xAC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005f1430(void* self, void* /*edx*/) {
    uint32_t i = 0u;
    uint8_t cl;
    do {
        cl = h2::g<uint8_t>(0x0069CE74u + i);
        h2::gset<uint8_t>(0x006CD0B4u + i, cl);
        ++i;
    } while (cl != 0);
    i = 0u;
    do {
        cl = h2::g<uint8_t>(0x0069CD74u + i);
        h2::gset<uint8_t>(0x006CD074u + i, cl);
        ++i;
    } while (cl != 0);
    const uint32_t r = F5f1430_Call3(self);
    if ((r & 0xFFu) == 0u) return r;
    h2::gset<uint8_t>(0x006CD138, 0);
    h2::gset<uint32_t>(0x006CD134, 0x20u);
    const uint32_t r2 = F5f1430_Call43(self, r);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
