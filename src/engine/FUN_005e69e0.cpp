// FUN_005e69e0 -- 0x005E69E0 -- scriptvm.cpp: empty a record stack (destroying kind-4 records), ask object a1 for a count (vf23, out parameter), then push that many records through 0x005EAD10.
//
//   uint32_t __thiscall FUN_005e69e0(void* this, void* a1, uint32_t a2, void* stk);     // RET 0xC; ECX = this; EAX = the count the vf23 call stored (re-read from the stack slot after the loop)
//
//   stk: [stk+0] = records (8 bytes: dword value, byte kind at +4), [stk+8] = count.
//   while (count > 0) {                              // `ja`, unsigned; count re-read from memory after each step
//       --[stk+8]; rec = [stk+0] + 8*[stk+8];
//       if (byte rec[4] == 4) rec[0]->vf10();        // `call [edx+0x28]`, no stack argument, EAX unused, receiver unknown slot 10 (the record's object: a destructor-like call)
//       byte rec[4] = 0;
//   }
//   a1.vf23(&n);                                     // `call [eax+0x5c]`, ONE stack argument = the address of the original's stack slot that HELD the third argument (`lea ecx,[esp+0x20]`):
//                                                    // a 4-byte slot, initially stk; the callee stores the count there, receiver unknown slot 23
//   for (i = 0; i < n; ++i) { slot = [stk+0] + 8*[stk+8]; [stk+8]++; 0x005EAD10(ECX = slot, a1, a2, this); }     // __thiscall, THREE stack arguments (RET 12); n re-read from the slot each pass
//   return n;
//
// R2: the out slot is 4 bytes in the original (an argument slot); the mock writes exactly 4 bytes. Verified in the function lab (tests/lab/FUN_005e69e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e69e0(void* self, void* /*edx*/, void* a1, uint32_t a2, void* stk) {
    uint32_t cnt = h2::rd<uint32_t>(stk, 8);
    if (cnt != 0) {
        do {
            const uint32_t base = h2::rd<uint32_t>(stk, 0);
            cnt = cnt - 1u;
            uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base)) + cnt * 8u;
            h2::wr<uint32_t>(stk, 8, cnt);
            if (rec[4] == 4) {
                void* const obj = h2::rdp(rec, 0);
                h2::vcall<uint32_t>(obj, 10);
            }
            rec[4] = 0;
            cnt = h2::rd<uint32_t>(stk, 8);
        } while (cnt != 0);
    }
    volatile uint32_t n = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stk));      // the original reuses its third argument's stack slot as the out parameter
    h2::vcall<uint32_t>(a1, 23, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&n)));
    uint32_t i = 0;
    if (n != 0) {
        do {
            const uint32_t eax = h2::rd<uint32_t>(stk, 8);
            const uint32_t edx = h2::rd<uint32_t>(stk, 0);
            h2::wr<uint32_t>(stk, 8, eax + 1u);
            h2::callThis<uint32_t>(0x005EAD10, reinterpret_cast<void*>(static_cast<uintptr_t>(edx + eax * 8u)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), a2, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
            ++i;
        } while (i < n);
    }
    return n;
}

} // namespace h2::impl
