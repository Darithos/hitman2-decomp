// FUN_0048a810 -- 0x0048A810 -- walk the object list returned by 0x00489E80 and set or clear bit 2 of each member's flags ([item+0x84]), only for the members whose name equals `name` when a
// non-empty name is given (action.cpp).
//
//   uint32_t __thiscall FUN_0048a810(void* this, const char* name, uint32_t flag);    // RET 8; EAX = the list pointer when the list is empty, else the list's count dword (re-read at the loop test)
//
//   list = 0x00489E80(this);                          // __thiscall, no stack arg (RET), writes ALL of EAX on every path (read from its asm: `mov eax,[edi+0x12c]` first, `lea eax,[edi+0xa8]` on the null path)
//   if (list->count == 0) return list;                // `mov ecx,[eax] ; test ecx,ecx ; jz` with EAX = list still live: the list POINTER is returned
//   i = 0;  p = list + 4;
//   do {
//       item = *p;
//       if (name == 0 || *name == 0 || 0x00619070(name, [item+0xA0]) == 0) {      // __cdecl (add esp,8 after the call), 2 args = the name and the item's name pointer: strcmp-like, only tested for zero
//           f = [item+0x84];  f = ((uint8)flag != 0) ? f & ~4 : f | 4;  [item+0x84] = f;
//       }
//       ++i;  p += 4;
//   } while (i != list->count);                       // the count is RE-READ from the list after the body (`mov ecx,[esp+0x10] ; mov eax,[ecx]`): EAX = that value at the exit
//   return list->count;
//
// Frame: `push ecx ; push ebx` reserve one dword (the list pointer, [esp+4]) and save EBX; nothing else is stored on the stack that a callee could see.
// PADDING INSIDE THE SIZE: `lea ecx,[ecx]` (3 bytes) at 0x0048A82D, loop-head alignment filler, EXECUTED once (fall-through before the loop); this C++ does not reproduce it (no effect).
// x87: none. Globals: none. No virtual call. Callers: none direct (vtable slot only).
// Verified in the function lab (tests/lab/FUN_0048a810.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048a810(void* self, void* /*edx*/, const char* name, uint32_t flag) {
    const uint32_t listAddr = h2::callThis<uint32_t>(0x00489E80, self);
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
    if (h2::rd<uint32_t>(list, 0) == 0u) return listAddr;
    uint32_t i = 0u;
    uint32_t p = listAddr + 4u;
    uint32_t count;
    do {
        void* const item = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0);
        bool apply = true;
        if (name != nullptr && *name != 0) {
            const uint32_t itemName = h2::rd<uint32_t>(item, 0xA0);
            apply = (h2::callCdecl<uint32_t>(0x00619070, name, itemName) == 0u);
        }
        if (apply) {
            uint32_t f = h2::rd<uint32_t>(item, 0x84);
            if ((flag & 0xFFu) != 0u) f &= 0xFFFFFFFBu; else f |= 4u;
            h2::wr<uint32_t>(item, 0x84, f);
        }
        count = h2::rd<uint32_t>(list, 0);
        ++i;
        p += 4u;
    } while (i != count);
    return count;
}

} // namespace h2::impl
