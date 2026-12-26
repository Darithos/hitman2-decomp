// ZInputActions_GetActionMap_00408F70 -- 0x00408F70 -- actions.cpp: find the entry of the action-map list (this+0x121C) whose name string (+0xC) equals `name`; 0 when none matches or name is null.
//
//   void* __thiscall ZInputActions_GetActionMap_00408F70(ZInputActions* this, const char* name);   // RET 4; EAX = the entry or 0 (written in full on every path: `xor eax,eax` / `mov eax,esi`)
//
//   if (name == 0) return 0;  e = [this+0x121C];  if (e == 0) return 0;
//   e.vf18(&it);  n = e.vf20(&it);                                  // list slots 0x48 / 0x50, one stack argument each (12-byte local iterator, `sub esp,0xC`)
//   while (it.first != 0) {
//       s = [n+0xC];
//       if (s == 0 || 0x00619070(name, s) == 0) { if (s != 0) return n; }      // 0x00619070: strcmp-style, __cdecl, two arguments (`add esp,8` after); 0 = equal
//       n = [this+0x121C].vf20(&it);                                // the list pointer is re-read before every step
//   }
//   return 0;
//
// Reading: `s == 0` skips the entry; a match (compare result 0) returns the entry. The original's `mov edi,edi` filler at 0x00408FAE (2 bytes) is not reproduced: pad 00408FAE(2 bytes, skipped).
// Convention: __thiscall (ECX is read first: `mov edi,ecx`), one stack argument, RET 4. Slots 18 / 20 belong to the list object (receiver class not identified: the mock arity is the call's one pushed argument,
// the callee's RET 4 is assumed from the other users of the same slots in this file family).
// Verified in the function lab (tests/lab/ZInputActions_GetActionMap_00408F70.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZInputActions_GetActionMap_00408F70(void* self, void* /*edx*/, const char* name) {
    if (name == nullptr) return 0u;
    void* e = h2::rdp(self, 0x121C);
    if (e == nullptr) return 0u;
    uint8_t it[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(it));
    uint32_t n = h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 20, static_cast<void*>(it));
    if (h2::rd<uint32_t>(it, 0) == 0u) return 0u;
    for (;;) {
        const uint32_t s = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(n)), 0xC);
        if (s != 0u) {
            if (h2::callCdecl<uint32_t>(0x00619070, name, s) == 0u) return n;
        }
        n = h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 20, static_cast<void*>(it));
        if (h2::rd<uint32_t>(it, 0) == 0u) return 0u;
    }
}

} // namespace h2::impl
