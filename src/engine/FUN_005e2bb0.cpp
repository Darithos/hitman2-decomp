// FUN_005e2bb0 -- 0x005E2BB0 -- recursively free an SDL tree: for a node chain, free the right subtree (node+9), destroy the node's embedded vector (node+0xD) and free the node.
//
//   uint32_t __thiscall FUN_005e2bb0(void* this, void* node);        // RET 4 (callers 0x005E234D in FUN_005E2310 and itself)
//
//   if (node == 0) return;                                           // `test esi,esi ; jz end`: no EAX write -> EAX = the caller's EAX (`entryEax`)
//   do {
//       this.0x005E2BB0(node->0x9);                                  // recursion, __thiscall, one stack argument (RET 4); the field is read BEFORE the call, result dead
//       next = node->0x5;                                            // read AFTER the recursive call (`mov edi,[esi+5]`)
//       0x005D6260(node + 0xD);                                      // __thiscall, no stack argument, plain RET: free the embedded vector's block
//       0x005C93B0(node, 0x1D);                                      // __thiscall-looking call (`mov ecx,ebx` before it; the callee ignores ECX), RET 8: free(node, 0x1D)
//       node = next;
//   } while (next != 0);
//   return <result of the last 0x005C93B0 call>;                      // nothing writes EAX after it; 0x005C93B0 writes EAX first thing, so a plain call returns what the original leaves
// Fields are at odd offsets (+5, +9, +0xD): accessed through h2::rd. Verified in the function lab (tests/lab/FUN_005e2bb0.cpp; EaxThunk; every callee mocked at its call site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e2bb0(void* self, uint32_t entryEax, uint32_t node) {
    if (node == 0u) return entryEax;
    uint32_t r;
    for (;;) {
        const void* const n = reinterpret_cast<const void*>(static_cast<uintptr_t>(node));
        h2::callThis<uint32_t>(0x005E2BB0, self, h2::rd<uint32_t>(n, 9));
        const uint32_t next = h2::rd<uint32_t>(n, 5);
        h2::callThis<uint32_t>(0x005D6260, static_cast<const uint8_t*>(n) + 0xD);
        r = h2::callThis<uint32_t>(0x005C93B0, self, node, 0x1Du);
        if (next == 0u) break;
        node = next;
    }
    return r;
}

} // namespace h2::impl
