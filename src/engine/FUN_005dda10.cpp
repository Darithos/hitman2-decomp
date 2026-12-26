// FUN_005dda10 -- 0x005DDA10 -- insert a new 20-byte node holding a copy of a string range BEFORE the node `pos` of a circular doubly linked list (std::list<string>-style insert) and store the
// new node's address in `*pOut`.
//
//   void* __stdcall FUN_005dda10(void** pOut, void* pos, const void* range);   // RET 12, ECX is not an input (never read; the caller loads `mov ecx,esi` but the function does not use it)
//                                                                               //   (the only caller, 0x005D72DD: three pushes, `lea ecx,[esp+0x48] ; push ecx ; mov ecx,esi ; call`)
//
//   node = 0x005C9380(0x14) ;                                  // allocate 20 bytes (__stdcall, RET 4)
//   0x005D6750(node+8, range) ;                                // string copy-constructor: a REGISTER convention, ECX = node+8 (the string), EDX = range, no stack argument, plain RET; its result is dead
//   [node] = pos ; [node+4] = [pos+4] ;                        // next = pos, prev = pos->prev
//   [[pos+4]] = node ;                                         // prev->next = node (the pointer is RE-READ from [pos+4]: `mov edx,[eax+4]`)
//   [pos+4] = node ; [*pOut] = node ;
//   return pOut ;                                              // `mov eax,[esp+8]` is the last load into EAX: EAX = the FIRST argument, all of EAX
// The node pointer is kept in ESI across the calls (not re-read); [pos+4] is read twice (before and after the store to [node+4]), in the original's order.
// Verified in the function lab (tests/lab/FUN_005dda10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dda10(void* /*ecx*/, void* /*edx*/, void* pOut, void* pos, const void* range) {
    void* const node = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callStd<uint32_t>(0x005C9380, 0x14u)));
    typedef void(__fastcall * StrCopyFn)(void* /*ecx*/, const void* /*edx*/);
    reinterpret_cast<StrCopyFn>(h2::resolveCall(0x005D6750))(static_cast<uint8_t*>(node) + 8, range);
    const uint32_t nodeAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
    h2::wr<uint32_t>(node, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pos)));
    h2::wr<uint32_t>(node, 4, h2::rd<uint32_t>(pos, 4));
    void* const prev = h2::rdp(pos, 4);
    h2::wr<uint32_t>(prev, 0, nodeAddr);
    h2::wr<uint32_t>(pos, 4, nodeAddr);
    h2::wr<uint32_t>(pOut, 0, nodeAddr);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pOut));
}

} // namespace h2::impl
