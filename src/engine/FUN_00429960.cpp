// FUN_00429960 -- 0x00429960 -- geombuffer.cpp (module guess; census r1225, no Ghidra function; referenced only as a virtual slot: tables 0x0063F598 and
// 0x0063F5F8, dword 0x0063F608; no direct caller): removes / flags the entries of a geometry buffer keyed by obj's key [obj+0x6C].
//
//   uint32_t __thiscall FUN_00429960(void* this, void* obj);   // ECX = this (read: `mov esi,ecx`), RET 4
//
//   key = [obj+0x6C];  r = this->0x00429AA0([this+0x39], key);  n = (r >> 16) + (r & 0xFFFF);
//   for (i = 0; i < n; ++i) { e = [[this+0x39] + i*4]; [e+0x3C] |= 0x01000000; this->0x00429A60([e+0x6C], obj); }   (the table pointer re-read each time)
//   slot = [this+0x1D] + key*4;  p = [slot];  [slot+4] = 1;
//   while (p) { q = p; p = [p+0xC]; (this+4)->0x005C1C00(q); }   (the next pointer read BEFORE the call)
//   [slot] = 0;  return [obj+0x3C] |= 0x01000000;
//
// EAX: the new [obj+0x3C] (written in full). The original also stores key into its own argument slot (`mov [esp+0x18],eax` at 0x0042996E) and re-reads
// it from there at 0x004299B1: writes own arg slot (thiscall, callee-pop: the caller's slot is dead after the RET 4); this version keeps key in a local.
// The callees are thiscall: 0x00429AA0 RET 8, 0x00429A60 RET 8, 0x005C1C00 RET 4 (read from their own RET n).
// pad 0x0042998E (2 bytes, `mov edi,edi`, executed when n != 0) and pad 0x004299C9 (7 bytes, `lea esp,[esp]`, executed when the list is not empty):
// alignment filler of the original's loop heads, not reproduced by this C++ version.
// Verified in tests/lab/FUN_00429960.cpp. Size 153 (0x00429960..0x004299F8). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429960(void* self, void* /*edx*/, void* obj) {
    const uint32_t key = h2::rd<uint32_t>(obj, 0x6C);
    const uint32_t r = h2::callThis<uint32_t>(0x00429AA0, self, h2::rd<uint32_t>(self, 0x39), key);
    const uint32_t n = (r >> 16) + (r & 0xFFFFu);
    for (uint32_t i = 0; i < n; ++i) {
        uint8_t* const e = (uint8_t*)h2::rdp(h2::rdp(self, 0x39), i * 4);
        h2::wr<uint32_t>(e, 0x3C, h2::rd<uint32_t>(e, 0x3C) | 0x01000000u);
        h2::callThis<void>(0x00429A60, self, h2::rd<uint32_t>(e, 0x6C), obj);
    }
    uint8_t* const slot = (uint8_t*)h2::rdp(self, 0x1D) + key * 4;
    uint8_t* p = (uint8_t*)h2::rdp(slot, 0);
    h2::wr<uint32_t>(slot, 4, 1u);
    void* const owner = (uint8_t*)self + 4;
    while (p) {
        uint8_t* const q = p;
        p = (uint8_t*)h2::rdp(p, 0xC);
        h2::callThis<void>(0x005C1C00, owner, q);
    }
    h2::wr<uint32_t>(slot, 0, 0u);
    const uint32_t v = h2::rd<uint32_t>(obj, 0x3C) | 0x01000000u;
    h2::wr<uint32_t>(obj, 0x3C, v);
    return v;
}

} // namespace h2::impl
