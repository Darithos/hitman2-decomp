// FUN_0053eb30 -- 0x0053EB30 -- append a pair (a1, a2) to a fixed table of at most 0x100 eight-byte entries (ingamemap.cpp; the only caller is FUN_00542270 at 0x00542379:
// `push eax ; call 0x0053EB30`, a1/a2 two stack arguments, `this` in ECX). The table starts at this+0x1C, the count lives at this+0x18.
//
//   uint32_t __thiscall FUN_0053eb30(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the new count (all of EAX: `mov eax,[this+0x18] ; inc eax`)
//
//   if (count + 1 > 0x100 (unsigned))               // `mov eax,[esi+0x18] ; inc eax ; cmp eax,0x100 ; jbe ok`
//       { h = [0x006A8C88]; if (h) h(); else INT3; }    // g_pInt3Handler, the engine's assert/break hook: no argument, result dead; execution continues after it
//   i = [this+0x18];                                 // RE-READ after the handler call
//   [this + i*8 + 0x1C] = a1;  [this + i*8 + 0x20] = a2;     // the address wraps modulo 2^32 like the `lea`: count = 0xFFFFFFFF writes this+0x14 and this+0x18
//   n = [this+0x18] + 1;                              // RE-READ after the two stores (they can overlap this+0x18)
//   [this+0x18] = n;  return n;
//
// Global read: 0x006A8C88 (g_pInt3Handler, once, only on the overflow path). The handler is assumed to read no register / stack argument and to preserve EBX/ESI/EDI like any callee
// (same assumption as CCheckVisible_dtor_CCheckVisible).
// Verified in the function lab (tests/lab/FUN_0053eb30.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0053eb30(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (h2::rd<uint32_t>(self, 0x18) + 1u > 0x100u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    const uint32_t i = h2::rd<uint32_t>(self, 0x18);
    const uint32_t entry = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + i * 8u;
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(entry + 0x1Cu)), 0, a1);
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(entry + 0x20u)), 0, a2);
    const uint32_t n = h2::rd<uint32_t>(self, 0x18) + 1u;
    h2::wr<uint32_t>(self, 0x18, n);
    return n;
}

} // namespace h2::impl
