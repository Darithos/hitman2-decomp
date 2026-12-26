// FUN_0040e480 -- 0x0040E480 -- actions.cpp: does the enumerator at this+4 hold an entry whose name ([member+0xD], a string pointer) equals the argument (0x00619070 compare returns 0)?
//
//   uint32_t __thiscall FUN_0040e480(void* this, const char* a1);   // RET 4; EAX = 1 when found, 0 when not, (caller's EAX & 0xFFFFFF00) when this+4 == 0 (only `xor al,al` runs there)
//
//   e = [this+4];  if (e == 0) return entryEax & 0xFFFFFF00;   // jz -> `xor al,al`: EAX = entry EAX with AL cleared -> second parameter entryEax
//   e.vf18(&buf);                                              // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//   x = [this+4].vf21(&buf);                                   // call [vt+0x54], one stack arg; [this+4] re-read
//   while (x != 0) {
//       m = [x];  if (cmp(a1, [m+0xD]) == 0) return 1;         // 0x00619070: __cdecl, two arguments (RET, caller add esp,8); `mov al,1` after a tested-zero EAX -> EAX = 1
//       x = [this+4].vf21(&buf);
//   }
//   return 0;                                                  // `xor al,al` after a tested-zero EAX -> EAX = 0
//
// Slots: the enumerator's (this+4) slots 18 / 21, class not known (slot = offset/4), mock arity from the pushes. Frame room: the original's 12 bytes (R2); the mocks fill all 12.
// pad 0x0040E4AD (3 bytes, `lea ecx,[ecx]`, loop alignment): skipped.
// Verified in the function lab (tests/lab/FUN_0040e480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040e480(void* self, uint32_t entryEax, const char* a1) {
    void* e = h2::rdp(self, 4);
    if (e == nullptr) return entryEax & 0xFFFFFF00u;
    uint8_t buf[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
    e = h2::rdp(self, 4);
    void* x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    while (x != nullptr) {
        void* const m = h2::rdp(x, 0);
        const char* const name = reinterpret_cast<const char*>(h2::rd<uint32_t>(m, 0xD));
        if (h2::callCdecl<uint32_t>(0x00619070, a1, name) == 0u) return 1u;
        e = h2::rdp(self, 4);
        x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    }
    return 0u;
}

} // namespace h2::impl
