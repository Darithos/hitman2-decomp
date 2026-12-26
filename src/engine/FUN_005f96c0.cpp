// FUN_005f96c0 -- 0x005F96C0 -- soundgraph.cpp: SAVE a list to a stream: write the list length, then every node's value, walking the chain of nodes stored inside `this` (8 bytes per node: value, next;
// index n lives at this + n*8 + 8).
//
//   uint32_t __thiscall FUN_005f96c0(void* this, void* stream, uint32_t head);      // RET 8; ECX read (EDI = this); EBX = stream (arg1), ESI = head (arg2)
//
//   n = 0x005F9680(this, head) ;                           // __thiscall, one stack argument, RET 4: the number of nodes in the chain starting at head
//   w1 = *(fn*)0x00664434 ; r = w1(stream, n) ;            // `call dword ptr [0x00664434]` (memory operand: read at the call; pristine 0x0042BDC0 = __thiscall(stream, value) RET 4, returns the stream)
//   if (head == 0 || head == 0x80000000) return r ;
//   node = this + head*8 + 8 ; if (node == 0) return r ;  // (`lea esi,[edi+esi*8+8] ; test esi,esi`: only when the sum wraps to 0)
//   w2 = *(fn*)0x006643DC (EBP, loaded once, the same pristine target) ;
//   for (;;) { r = w2(stream, [node]) ; next = [node+4] (read AFTER the call) ;
//              if (next == 0 || next == 0x80000000) return r ; node = this + next*8 + 8 ; if (node == 0) return r ; }
//
// EAX AT THE RET: the result of the last writer call, in full (`call ebp` / `call [0x00664434]`: no instruction writes EAX afterwards; the pristine writer writes EAX = the stream on its only path, so no
// callee-EAX preload is used: the pointer dwords are .rdata constants, limit noted in the lab test). Both writers take ONE stack argument (RET 4 each, read from the pristine bytes at 0x0042BDC0).
// Verified in the function lab (tests/lab/FUN_005f96c0.cpp; the two .rdata function-pointer dwords are patched to logging mocks for the test and restored). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f96c0(void* self, void* /*edx*/, void* stream, uint32_t head) {
    const uint32_t count = h2::callThis<uint32_t>(0x005F9680, self, head);
    uint32_t r = h2::callThis<uint32_t>((uintptr_t)h2::g<uint32_t>(0x00664434), stream, count);
    if (head == 0u || head == 0x80000000u) return r;
    uint32_t node = (uint32_t)(uintptr_t)self + head * 8u + 8u;
    if (node == 0u) return r;
    const uintptr_t w2 = h2::g<uint32_t>(0x006643DC);
    for (;;) {
        r = h2::callThis<uint32_t>(w2, stream, h2::rd<uint32_t>((void*)(uintptr_t)node, 0));
        const uint32_t next = h2::rd<uint32_t>((void*)(uintptr_t)node, 4);
        if (next == 0u || next == 0x80000000u) return r;
        node = (uint32_t)(uintptr_t)self + next * 8u + 8u;
        if (node == 0u) return r;
    }
}

} // namespace h2::impl
