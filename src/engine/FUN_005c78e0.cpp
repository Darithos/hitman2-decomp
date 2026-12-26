// FUN_005c78e0 -- 0x005C78E0 -- allocate and initialise a 0x1C-byte list node: { next = 0, prev = 0, value }, returns the node or 0 when the allocator fails (caller AddMinMax 0x005C7A26).
//
//   void* __stdcall-like FUN_005c78e0(void* /*ecx: the caller's this, never read*/, uint32_t value);    // RET 4; the caller does `push value ; mov ecx,esi ; call` but the function overwrites ECX first
//
//   a = [[0x006643CC]] ;                                  // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; read once
//   node = a ? a->vf1(0x1C) : 0x005A0D7B(0x1C) ;         // vf1 = call [vt+4], one stack argument (RET 4), ECX = a (the allocator's operator new, 0x0041B630); else the CRT malloc front end (__cdecl, `add esp,4`)
//   if (node == 0) return 0 ;                             // `xor eax,eax`
//   [node] = 0 ; [node+4] = 0 ; [node+8] = value ; return node ;     // EAX = node (all of EAX)
//
// EAX AT THE RET: the callee's result, full. Allocator vf1 (0x0041B630) ends `mov eax,edi`, and 0x005A0D7B -> 0x005A0D8D writes EAX on every path (xor eax,eax / the allocation result), so neither leaks
// the entry EAX. Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005c78e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005c78e0(void* /*ecx*/, void* /*edx*/, uint32_t value) {
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    void* node;
    if (alloc) node = h2::vcall<void*>(alloc, 1, 0x1Cu);
    else node = h2::callCdecl<void*>(0x005A0D7B, 0x1Cu);
    if (node == nullptr) return nullptr;
    h2::wr<uint32_t>(node, 0, 0u);
    h2::wr<uint32_t>(node, 4, 0u);
    h2::wr<uint32_t>(node, 8, value);
    return node;
}

} // namespace h2::impl
