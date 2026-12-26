// FUN_005de030 -- 0x005DE030 -- free a binary tree of 0x1D-byte list/tree nodes (a std::map-style destructor walk): recurse into the right/child link, destroy the node's embedded
// object, free the node, continue with the "next" link in a loop.
//
//   uint32_t __thiscall FUN_005de030(void* this, void* node);        // RET 4; the callers are `mov ecx,[node+9]... push ; mov ecx,this ; call`
//
//   if (node == 0) return <the caller's EAX>;                         // `jz` before anything touches EAX: entryEax (second parameter)
//   do {
//       FUN_005de030(this, [node+9]);                                 // recursion (0x005DE030 itself, __thiscall, one stack argument, result dead)
//       next = [node+5];                                              // read AFTER the recursive call
//       0x005D6260(node+0xD);                                         // __thiscall, no stack argument: destroys the member at node+0xD (its result is dead)
//       r = 0x005C93B0(node, 0x1D);                                   // free(ptr, size): __stdcall, two stack arguments, RET 8; it starts with `mov eax,[0x6643CC]`, so its EAX never
//                                                                     //   depends on the EAX it is entered with; the full result stays in EAX
//       node = next;
//   } while (node != 0);
//   return r;                                                         // the last 0x005C93B0 result in full (`test edi,edi ; mov esi,edi ; jnz` do not touch EAX)
//
// ECX is loaded before the 0x005C93B0 call but the callee overwrites it before reading (mov ecx,[eax] at its first instruction): __stdcall.
// Verified in the function lab (tests/lab/FUN_005de030.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de030(void* self, uint32_t entryEax, void* node) {
    if (node == nullptr) return entryEax;
    uint32_t r = entryEax;
    do {
        h2::callThis<uint32_t>(0x005DE030, self, h2::rdp(node, 9));
        void* next = h2::rdp(node, 5);
        h2::callThis<uint32_t>(0x005D6260, static_cast<uint8_t*>(node) + 0xD);
        r = h2::callStd<uint32_t>(0x005C93B0, node, 0x1Du);
        node = next;
    } while (node != nullptr);
    return r;
}

} // namespace h2::impl
