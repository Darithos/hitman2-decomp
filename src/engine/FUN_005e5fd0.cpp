// FUN_005e5fd0 -- 0x005E5FD0 -- free a linked tree (SDL map nodes): for every node n of the list starting at `node`: free the subtree n->9, destroy the key string at n+0xD, free n (0x1D bytes).
//
//   uint32_t __thiscall FUN_005e5fd0(void* this, void* node);      // RET 4; callers 0x005E4B1D / 0x005E4C56 / 0x005E4CB6 (`push [esi+9] ; mov ecx,edi ; call`) and itself
//
//   if (node == 0) return <the caller's EAX>;                      // the null path writes no register but EBX/ESI: EAX = entry EAX (the hook stub passes it in EDX: `entryEax`)
//   do {
//       this.0x005E5FD0(n->0x9) ;                                  // recursive call, __thiscall, one argument, result dead; the next link is read AFTER it
//       next = n->0x5 ;
//       0x005D6260(n + 0xD) ;                                      // __thiscall, no stack argument, plain RET (ECX read), result dead
//       r = 0x005C93B0(n, 0x1D) ;                                  // __stdcall (RET 8; ECX is overwritten first: not read): `push 0x1D ; push n ; call`, EAX = its result
//       n = next ;
//   } while (next != 0) ;
//   return r ;                                                     // EAX = the result of the last 0x005C93B0 call (it writes EAX at its first instruction, whatever the caller's EAX was)
//
// Verified in the function lab (tests/lab/FUN_005e5fd0.cpp: the recursive call and both callees mocked; entry EAX driven through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e5fd0(void* self, uint32_t entryEax, void* node) {
    if (node == nullptr) return entryEax;
    uint32_t r = entryEax;
    void* n = node;
    for (;;) {
        h2::callThis<uint32_t>(0x005E5FD0, self, h2::rd<uint32_t>(n, 9));
        void* const next = h2::rdp(n, 5);
        h2::callThis<uint32_t>(0x005D6260, static_cast<uint8_t*>(n) + 0xD);
        r = h2::callStd<uint32_t>(0x005C93B0, n, 0x1Du);
        if (next == nullptr) break;
        n = next;
    }
    return r;
}

} // namespace h2::impl
