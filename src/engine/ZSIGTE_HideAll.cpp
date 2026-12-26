// ZSIGTE_HideAll -- 0x004A2730 -- hide every geometry object in the linked list of the ZSIGTE's group, except the one this->0xE5 refers to. EAX = the last call's result (see below).
//
//   uint32_t __thiscall ZSIGTE_HideAll(void* this);   // plain RET, no stack arguments (the only caller 0x004A248A is `mov ecx,<obj> ; call`)
//
//   eax = dword[this+0x78];                                  // `mov eax,[edi+0x78]`: this->0x78 is a group object, dereferenced unchecked (null would crash the original too)
//   node = dword[eax+0x50];                                  // first list node
//   while (node != 0) {                                      // `test esi,esi ; jz end` before the loop, `jnz` at its end
//       ref = [[0x006A8C64]+0x98]->0x00424300(node);         // g_pSysInterface re-read in every pass (`mov ecx,[g]` is INSIDE the loop), GeomPtrToRef: __thiscall, RET 4
//       if (ref != dword[this+0xE5])                         // `cmp eax,[edi+0xE5]` (unaligned dword, re-read every pass)
//           eax = node->0x005BC210(1);                       // Hide(true): __thiscall, one stack argument, RET 4
//       node = dword[node+0x60];                             // re-read after the call
//   }
//   return eax;
//
// EAX at the `ret`: with an empty list it is `[this+0x78]` (the pointer loaded first); otherwise the result of the last pass: the 0x005BC210 result when it was called, else the
// 0x00424300 result (`cmp` leaves EAX alone). Callee-EAX: 0x00424300 is a `mov ecx,[ecx+4] ; jmp 0x00428370` thunk and 0x00428370 ends in `xor eax,eax` / `mov eax,ebx` (full writes,
// three returns, RET 4); 0x005BC210 loads `mov eax,[esi+0x3c]` before its first branch (so no path returns the entry EAX) and ends in `ret 4`: the entry EAX of either callee is never
// returned, a plain call is exact. The frame (`push esi ; push edi`) is not visible. The `mov edi,edi` at 0x004A273E is loop-alignment padding that the original executes.
// Verified in the function lab (tests/lab/ZSIGTE_HideAll.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZSIGTE_HideAll(void* self, void* /*edx*/) {
    void* const group = rdp(self, 0x78);
    uint32_t eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(group));
    void* node = rdp(group, 0x50);
    while (node != nullptr) {
        void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
        eax = h2::callThis<uint32_t>(0x00424300, engine, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
        if (eax != rd<uint32_t>(self, 0xE5)) eax = h2::callThis<uint32_t>(0x005BC210, node, 1u);
        node = rdp(node, 0x60);
    }
    return eax;
}

} // namespace h2::impl
