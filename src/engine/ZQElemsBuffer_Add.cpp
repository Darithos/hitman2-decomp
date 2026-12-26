// ZQElemsBuffer_Add -- 0x004285F0 -- geombuffer.cpp: ask the allocator object [this] for a block of (a + 15) & ~15 bytes (second argument b passed on); when it fails (-1) report the
// error through the null-handler pointer global.
//
//   uint32_t __thiscall ZQElemsBuffer_Add(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the allocator's result (`mov eax,esi` on both returns, all of EAX)
//
//   r = 0x005B07F0([this], (a + 15) & 0xFFFFFFF0, b);      // __thiscall, ECX = [this], RET 8: two stack arguments (pushed b then the rounded size); writes EAX on every path
//   if (r == 0xFFFFFFFF) {
//       0x005A1945(0x00684AC4);                            // __cdecl (`push ; call ; add esp,4`): reports the failure; result unused
//       h = [0x006A8C88];                                  // the null-handler pointer global (read once, after the call)
//       if (h) h(); else INT3;                             // `call eax` (EAX = h) or an INT3 INSIDE the size; the code after the INT3 is live: both paths continue to the return
//   }
//   return r;
//
// The INT3 path is written as __debugbreak(); the lab drives it with a vectored handler that resumes after the breakpoint (as for FUN_005b0620). The handler is called through a plain
// function pointer (no arguments, the original passes none; EAX/ECX are whatever the compiler holds, the original has ECX = the allocator's leftover).
// Global: 0x006A8C88 (read, 4 bytes, the handler pointer). Verified in the function lab (tests/lab/ZQElemsBuffer_Add.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZQElemsBuffer_Add(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint32_t r = h2::callThis<uint32_t>(0x005B07F0, h2::rdp(self, 0), (a + 0xFu) & 0xFFFFFFF0u, b);
    if (r == 0xFFFFFFFFu) {
        h2::callCdecl<uint32_t>(0x005A1945, 0x00684AC4u);
        void (__cdecl* const h)() = reinterpret_cast<void (__cdecl*)()>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006A8C88)));
        if (h) h();
        else __debugbreak();
    }
    return r;
}

} // namespace h2::impl
