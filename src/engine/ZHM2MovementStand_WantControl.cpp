// ZHM2MovementStand_WantControl -- 0x0052A400 -- zhitman2movements.cpp: ZHM2MovementStand::WantControl(a1, a2, a3): with h = [this+0x244] (the hitman)
// and the input flags f = [[this+0x4]+0x440]: no when h+0xD5A is set or f has bit 0x80; yes (keep) when this+0x36B / +0x36A is set, or when h+0xB61 has
// bit 0x20 and f lacks bit 1; without the run bits (0x2000 / 0x4000): when h+0xB75 has bit 0x10000 and f does not, mark +0x36B / +0x36A from bits
// 0x4000 / 0x2000 of it and copy the dword [g_pSysInterface]+0x38 to h+0xD6E (unless it is the same address), yes; else when f has 0x400 yes; else
// clear +0x374 / +0x368 / h+0x1164 and return 0x00457C30(a1, a2, a3); with a run bit: r = 0x0052B110(a1, a2, a3), +0x368 = AL; AL != 0 -> no; else
// h+0x1164 = 1 unless h+0x11F0 == 1, h+0x1204 = 1 (bit 0x2000) or 2, yes.
//
//   bool __thiscall ZHM2MovementStand::WantControl(a1, a2, a3);   // RET 12
//
// EAX AT THE RET: AL = 0 / 1 written by the function over the upper bits of what EAX holds there: f, the address [g_pSysInterface]+0x38, h (the
// [this+0x244] read last on that path) or 0x0052B110's EAX; the 0x00457C30 path returns that callee's EAX, and 0x00457C30 is `mov al,1 ; ret 0xc`
// (partial EAX): both direct calls go through a naked preload thunk (UWC_CallEax3) that enters them with the original's EAX there (a3).
// Convention from the asm: ECX = this (moved to ESI), three stack arguments, RET 12. Direct calls 0x00457C30 (RET 12, reads no ECX itself; ECX = this
// is passed like the original) / 0x0052B110 (thiscall, RET 12). Global 0x006A8C64 (pointer, read once). The backward branch 0x0052A51E -> 0x0052A455
// is a shared exit, not a loop.
// Verified in the function lab (tests/lab/ZHM2MovementStand_WantControl.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn(a, b, c)   -- for a callee (RET 12) that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall UWC_CallEax3(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, dword ptr [esp + 20]
        mov  eax, dword ptr [esp + 24]
        call dword ptr [esp + 16]
        ret  24
    }
}
uint32_t UWC_U32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t UWC_Al(uint32_t eax, uint32_t al) { return (eax & 0xFFFFFF00u) | al; }
} // namespace

uint32_t __fastcall ZHM2MovementStand_WantControl(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    void* h = rdp(self, 0x244);
    const uint32_t busy = rd<uint32_t>(h, 0xD5A);
    const uint32_t f = rd<uint32_t>(rdp(self, 0x4), 0x440);
    if (busy != 0) return UWC_Al(f, 0);
    if (rd<uint8_t>(self, 0x36B) != 0 || rd<uint8_t>(self, 0x36A) != 0) return UWC_Al(f, 1);
    if ((rd<uint8_t>(h, 0xB61) & 0x20) != 0 && (f & 1u) == 0) return UWC_Al(f, 1);
    if ((f & 0x80u) != 0) return UWC_Al(f, 0);
    const uint32_t run = f & 0x2000u;
    if (run == 0 && (f & 0x4000u) == 0) {
        const uint32_t fl = rd<uint32_t>(h, 0xB75);
        if ((fl & 0x10000u) != 0 && (f & 0x10000u) == 0) {
            if ((fl & 0x4000u) != 0) wr<uint8_t>(self, 0x36B, 1);
            else if ((fl & 0x2000u) != 0) wr<uint8_t>(self, 0x36A, 1);
            uint8_t* src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
            uint8_t* dst = static_cast<uint8_t*>(h) + 0xD6E;
            if (dst != src) wr<uint32_t>(dst, 0, rd<uint32_t>(src, 0));
            return UWC_Al(UWC_U32(src), 1);
        }
        if ((f & 0x400u) != 0) return UWC_Al(f, 1);
        wr<uint32_t>(self, 0x374, 0);
        wr<uint8_t>(self, 0x368, 0);
        wr<uint8_t>(h, 0x1164, 0);
        return UWC_CallEax3(h2::resolveCall(0x00457C30), self, a3, a1, a2, a3);
    }
    const uint32_t r = UWC_CallEax3(h2::resolveCall(0x0052B110), self, a3, a1, a2, a3);
    wr<uint8_t>(self, 0x368, static_cast<uint8_t>(r));
    if (static_cast<uint8_t>(r) != 0) return UWC_Al(r, 0);
    void* h2p = rdp(self, 0x244);
    if (rd<uint32_t>(h2p, 0x11F0) != 1) wr<uint8_t>(h2p, 0x1164, 1);
    void* h3 = rdp(self, 0x244);
    if (run != 0) {
        wr<uint32_t>(h3, 0x1204, 1);
        return UWC_Al(UWC_U32(h3), 1);
    }
    wr<uint32_t>(h3, 0x1204, 2);
    return UWC_Al(UWC_U32(h2p), 1);
}

} // namespace h2::impl
