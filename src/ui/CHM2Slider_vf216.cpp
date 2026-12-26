// CHM2Slider vtable slot 216 -- 0x00534650 -- a jump-table switch on (a1 - 1) returning one of four dword fields of this (two of them behind an "unimplemented" assert).
//
//   uint32_t __thiscall CHM2Slider_vf216(CHM2Slider* this, uint32_t a1);    // RET 4; EAX = a field of this, or 0xFFFF9988
//
//   i = a1 - 1 (unsigned);  if (i > 0x1F) return 0xFFFF9988;
//   the byte table at 0x005346D4 maps i to a jump-table entry (0x005346B8, 7 dwords); read from the exe:
//       i = 0  (a1 = 1)   -> return [this+0x10]
//       i = 1  (a1 = 2)   -> return [this+0x14]
//       i = 3  (a1 = 4)   -> assert(); return [this+0x18]        // assert = `h = [0x006A8C88]; if (h) h(); else INT3;`, then the load
//       i = 7  (a1 = 8)   -> return [this+0x18]                  // the same load WITHOUT the assert (the table points into the middle of the assert block)
//       i = 15 (a1 = 16)  -> assert(); return [this+0x1C]
//       i = 31 (a1 = 32)  -> return [this+0x1C]                  // without the assert
//       every other i (the byte table says 6) -> 0xFFFF9988      // the default entry of the jump table
//
// EAX is set in full by every path (`mov eax,[esi+off]` / `mov eax,0xFFFF9988` come after the handler call), so the handler's EAX is dead; the handler (the global function pointer
// g_pInt3Handler, 0x006A8C88, a `void(*)()`) is called with EAX = its own address and ECX = the byte-table value (2 or 4: `movzx ecx,[..]` was the last write of ECX), through a naked thunk that
// reproduces those two registers (EDX is whatever the caller had, untouched here). The INT3 (null handler) path continues with the load, as the original does after the breakpoint.
// Global read (only on the two assert paths): 0x006A8C88. Unchecked by the lab: the handler is a mock (assumed to read no register).
// Verified in the function lab (tests/lab/CHM2Slider_vf216.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax, fn ; mov ecx, ecxVal ; call eax
__declspec(naked) void __fastcall CHM2Slider_vf216_CallHandler(uint32_t fn, uint32_t ecxVal) {
    __asm {
        mov  eax, ecx
        mov  ecx, edx
        call eax
        ret
    }
}
inline void Assert(uint32_t ecxVal) {
    const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
    if (fn != 0u) CHM2Slider_vf216_CallHandler(fn, ecxVal);
    else __debugbreak();
}
} // namespace

uint32_t __fastcall CHM2Slider_vf216(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t i = a1 - 1u;
    if (i > 0x1Fu) return 0xFFFF9988u;
    switch (i) {
        case 0:  return h2::rd<uint32_t>(self, 0x10);
        case 1:  return h2::rd<uint32_t>(self, 0x14);
        case 3:  Assert(2u); return h2::rd<uint32_t>(self, 0x18);
        case 7:  return h2::rd<uint32_t>(self, 0x18);
        case 15: Assert(4u); return h2::rd<uint32_t>(self, 0x1C);
        case 31: return h2::rd<uint32_t>(self, 0x1C);
        default: return 0xFFFF9988u;
    }
}

} // namespace h2::impl
