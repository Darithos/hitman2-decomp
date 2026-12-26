// FUN_00427340 -- 0x00427340 -- geombuffer.cpp: recursively release a tree of child objects of `a`, then destroy the remaining list of `a` through its virtual slot 157.
//
//   uint32_t __thiscall FUN_00427340(void* this, void* a);   // RET 4; EAX = 0 on every path (the last instruction that writes EAX is `mov eax,[edi+0x50]` and the exits need EAX == 0)
//
//   n = [a+0x50];
//   while (0x00429240(n) != 0) {              // __thiscall (ECX = n, null-safe: returns 0 for null), plain RET, EAX = 0 / 1 (full writes)
//       this->0x00427340([n+0x54]);           // RECURSION through the address (the lab mocks it), one stack argument
//       n = [n+0x60];
//   }
//   while ((n = [a+0x50]) != 0) a->vf157(n, 0);     // call [[a]+0x274] (slot 157, vtable read each time), TWO stack arguments (pushed 0 then n); result unused; [a+0x50] re-read afterwards
//   return 0;
//
// Receiver of slot 157: `a` (an object passed in by the caller, its class is not visible here: receiver unknown slot 157; the original pushes 2 arguments and fixes nothing up, so its
// real receivers pop 2). No virtual result reaches EAX. Verified in the function lab (tests/lab/FUN_00427340.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00427340(void* self, void* /*edx*/, void* a) {
    void* n = h2::rdp(a, 0x50);
    if (h2::callThis<uint32_t>(0x00429240, n) != 0u) {
        do {
            h2::callThis<uint32_t>(0x00427340, self, h2::rd<uint32_t>(n, 0x54));
            n = h2::rdp(n, 0x60);
        } while (h2::callThis<uint32_t>(0x00429240, n) != 0u);
    }
    for (;;) {
        void* const node = h2::rdp(a, 0x50);
        if (!node) break;
        h2::vcall<uint32_t>(a, 157, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)), 0u);
    }
    return 0u;
}

} // namespace h2::impl
