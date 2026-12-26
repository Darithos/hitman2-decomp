// ZActionMap_GetActionBase -- 0x0040A2D0 -- actions.cpp: find the entry of the map's action list (this+0x1D) whose name string (+8) equals `name`; 0 when none matches or name is null.
//
//   void* __thiscall ZActionMap_GetActionBase(ZActionMap* this, const char* name);   // RET 4; EAX = the entry or 0 (written in full on both exits: `xor eax,eax` / `mov eax,edi`)
//
//   if (name == 0) return 0;  e = [this+0x1D];  if (e == 0) return 0;
//   e.vf18(&it);  n = e.vf20(&it);                                  // list slots 0x48 / 0x50, one stack argument each (12-byte local iterator, `sub esp,0xC`)
//   while (it.first != 0) {                                         // the first test happens before the loop is entered, the next one after every step
//       if (n != 0 && (s = [n+8]) != 0 && strcmp(name, s) == 0) return n;    // the original inlines the strcmp (two characters per iteration; equality is all that is tested)
//       n = [this+0x1D].vf20(&it);                                  // the list pointer is re-read before every step
//   }
//   return 0;
//
// The original's `lea ecx,[ecx]` fillers at 0x0040A30D (3 bytes) and 0x0040A31D (3 bytes) are not reproduced: pad 0040A30D(3 bytes, skipped), pad 0040A31D(3 bytes, skipped).
// Convention: __thiscall (ECX is read first: `mov ebp,ecx`), one stack argument, RET 4. Slots 18 / 20 belong to the list object (receiver class not identified).
// Verified in the function lab (tests/lab/ZActionMap_GetActionBase.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActionMap_GetActionBase(void* self, void* /*edx*/, const char* name) {
    if (name == nullptr) return 0u;
    void* const e = h2::rdp(self, 0x1D);
    if (e == nullptr) return 0u;
    uint8_t it[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(it));
    uint32_t n = h2::vcall<uint32_t>(h2::rdp(self, 0x1D), 20, static_cast<void*>(it));
    if (h2::rd<uint32_t>(it, 0) == 0u) return 0u;
    for (;;) {
        if (n != 0u) {
            const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(n)), 8)));
            if (s != nullptr) {
                const char* a = name;
                while (*a == *s && *a != '\0') { ++a; ++s; }
                if (*a == *s) return n;                     // both ended on the same NUL / equal
            }
        }
        n = h2::vcall<uint32_t>(h2::rdp(self, 0x1D), 20, static_cast<void*>(it));
        if (h2::rd<uint32_t>(it, 0) == 0u) return 0u;
    }
}

} // namespace h2::impl
