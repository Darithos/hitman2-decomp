// FUN_005f2480 -- 0x005F2480 -- sound.cpp: initialises the OpenAL device: loads the library entry points (0x005F1D00), opens the default device, creates
// and activates a context and, when an EAX extension is present (0x005F2280), looks up "EAXSet" / "EAXGet"-style procedures; then sets the distance model.
// The OpenAL entry points are function pointers in .bss (filled by 0x005F1D00), all __cdecl (the caller pops: `add esp,n` after each call).
//
//   uint32_t FUN_005f2480(void* this);    // ECX handed on unread (to 0x005F2280; neither callee reads it), no stack argument, plain RET; result in AL
//
//   r = 0x005F1D00();  if (!(AL = r)) return r;                         // loads the DLL, AL = success (writes the full EAX: LoadLibrary's result first)
//   dev = [0x006CD24C](0);                                               // alcOpenDevice(NULL)
//   if (!dev) return 0x005A1945(0x0069D3FC) & ~0xFF;                       // printf-style message (cdecl), AL = 0
//   ctx = [0x006CD230](dev, 0);                                           // alcCreateContext
//   if ((r = [0x006CD1D8](dev))) return r & ~0xFF;                         // alcGetError
//   [0x006CD1E4](ctx);                                                    // alcMakeContextCurrent
//   if ((r = [0x006CD1D8](dev))) return r & ~0xFF;
//   if (AL of 0x005F2280(this)) {                                         // EAX extension present
//       char a[7] = bytes of 0x0069D3F4 (4) / 0x0069D3F8 (2) / 0x0069D3FA (1);  char b[7] = 0x0069D3EC / 0x0069D3F0 / 0x0069D3F2;   (two 7-byte names)
//       [0x006CD25C] = [0x006CD1B0](a);                                    // alGetProcAddress
//       e = [0x006CD1B0](b);
//       [0x006CD260] = e; [0x006CD264] = [0x006CD25C] (re-read); [0x006CD268] = e;
//   }
//   [0x006CD1C4](0xD002);                                                 // alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED)
//   return ([0x006CD1C0]() & ~0xFF) | 1;                                   // `mov al,1`
//
// EAX (R1 / callee-EAX): every exit writes only AL (`xor al,al` / `mov al,1`) or returns 0x005F1D00's EAX; bits 8..31 are the EAX of the last call. The
// targets of the function pointers are library code (not in the exe) that may not write EAX, so every pointer call goes through a naked helper that
// enters the target with the EAX the original had at that call (the previous call's result, or the address of the name buffer for the first
// alGetProcAddress). The direct callees 0x005F1D00 and 0x005A1945 write the full EAX before any return (LoadLibrary's result / `lea eax,..`).
// Unresolvable calls (`call [0x006CD...]`): cdecl, the argument counts from the original's own `add esp,n` (1 / 2+1 / 1+1 / 1 / 1 / 0 dwords).
// Not naked as a whole: no EDX / x87 / flags subtleties. Verified in the function lab (tests/lab/FUN_005f2480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __cdecl(fn, eax[, a[, b]]): call the cdecl function fn(a, b) with EAX = eax at the call (the original's EAX there); returns the callee's EAX.
__declspec(naked) uint32_t __cdecl FUN_005f2480_P0(uint32_t /*fn*/, uint32_t /*eax*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        call dword ptr [esp + 4]
        ret
    }
}
__declspec(naked) uint32_t __cdecl FUN_005f2480_P1(uint32_t /*fn*/, uint32_t /*eax*/, uint32_t /*a*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [esp + 8]
        add  esp, 4
        ret
    }
}
__declspec(naked) uint32_t __cdecl FUN_005f2480_P2(uint32_t /*fn*/, uint32_t /*eax*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [esp + 12]
        add  esp, 8
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f2480(void* self, void* /*edx*/) {
    uint32_t r = h2::callThis<uint32_t>(0x005F1D00, self);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t dev = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD24C), r, 0u);
    if (dev == 0) return h2::callCdecl<uint32_t>(0x005A1945, 0x0069D3FCu) & 0xFFFFFF00u;
    const uint32_t ctx = FUN_005f2480_P2(h2::g<uint32_t>(0x006CD230), dev, dev, 0u);
    r = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD1D8), ctx, dev);
    if (r != 0) return r & 0xFFFFFF00u;
    r = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD1E4), r, ctx);
    r = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD1D8), r, dev);
    if (r != 0) return r & 0xFFFFFF00u;
    r = h2::callThis<uint32_t>(0x005F2280, self);
    if ((r & 0xFFu) != 0) {
        uint8_t a[8], b[8];
        const uint32_t a0 = h2::g<uint32_t>(0x0069D3F4);
        const uint16_t a4 = h2::g<uint16_t>(0x0069D3F8);
        const uint8_t a6 = h2::g<uint8_t>(0x0069D3FA);
        const uint32_t b0 = h2::g<uint32_t>(0x0069D3EC);
        const uint16_t b4 = h2::g<uint16_t>(0x0069D3F0);
        const uint8_t b6 = h2::g<uint8_t>(0x0069D3F2);
        h2::wr<uint32_t>(a, 0, a0);
        h2::wr<uint16_t>(a, 4, a4);
        h2::wr<uint8_t>(a, 6, a6);
        h2::wr<uint32_t>(b, 0, b0);
        h2::wr<uint16_t>(b, 4, b4);
        h2::wr<uint8_t>(b, 6, b6);
        const uint32_t pa = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
        r = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD1B0), pa, pa);
        h2::gset<uint32_t>(0x006CD25C, r);
        r = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD1B0), r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b)));
        const uint32_t first = h2::g<uint32_t>(0x006CD25C);
        h2::gset<uint32_t>(0x006CD260, r);
        h2::gset<uint32_t>(0x006CD264, first);
        h2::gset<uint32_t>(0x006CD268, r);
    }
    r = FUN_005f2480_P1(h2::g<uint32_t>(0x006CD1C4), r, 0xD002u);
    r = FUN_005f2480_P0(h2::g<uint32_t>(0x006CD1C0), r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
