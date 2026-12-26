// FUN_0040e220 -- 0x0040E220 -- actions.cpp: sibling of FUN_0040e1b0 with vf10 instead of vf9: for every entry of the enumerator at this+4 whose name ([member+0xD], string pointer) compares equal to
// the argument (0x00619070 returns 0), call the member's vf10.
//
//   uint32_t __thiscall FUN_0040e220(void* this, const char* a1);   // RET 4; EAX = the caller's EAX when this+4 == 0, else 0 (the loop ends on a 0 vf21 result)
//
//   e = [this+4];  if (e == 0) return entryEax;                // `jz` to the epilogue with EAX untouched -> second parameter entryEax
//   e.vf18(&buf);                                              // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//   x = [this+4].vf21(&buf);   if (x == 0) return 0;           // call [vt+0x54], one stack arg; [this+4] re-read
//   do {
//       m = [x];  if (cmp([m+0xD], a1) == 0) m.vf10();         // 0x00619070: __cdecl, two arguments (RET, caller add esp,8); vf10 = call [vt+0x28], NO stack argument, result ignored
//       x = [this+4].vf21(&buf);
//   } while (x != 0);
//   return 0;
//
// Slots: the enumerator's (this+4) slots 18 / 21 and the member's slot 10, classes not known (slot = offset/4), mock arity from the pushes (vf10 pushes nothing and the loop balances only with a
// callee that pops 0). Frame room: the original's 12 bytes (R2); the mocks fill all 12.
// pad 0x0040E24E (2 bytes, `mov edi,edi`, loop alignment): skipped.
// Verified in the function lab (tests/lab/FUN_0040e220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040e220(void* self, uint32_t entryEax, const char* a1) {
    void* e = h2::rdp(self, 4);
    if (e == nullptr) return entryEax;
    uint8_t buf[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
    e = h2::rdp(self, 4);
    void* x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    if (x == nullptr) return 0u;
    do {
        void* const m = h2::rdp(x, 0);
        const char* const name = reinterpret_cast<const char*>(h2::rd<uint32_t>(m, 0xD));
        if (h2::callCdecl<uint32_t>(0x00619070, name, a1) == 0u) h2::vcall<uint32_t>(m, 10);
        e = h2::rdp(self, 4);
        x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    } while (x != nullptr);
    return 0u;
}

} // namespace h2::impl
