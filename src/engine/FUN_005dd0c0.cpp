// FUN_005dd0c0 -- 0x005DD0C0 -- pop N entries off a script-VM value stack, releasing the object entries (the stack is an array of 8-byte entries {dword value, byte tag}:
// this+0 = array base, this+8 = entry count).
//
//   uint32_t __thiscall FUN_005dd0c0(void* this, uint32_t* pN);       // RET 4 (the only caller, 0x005D9CB4: `lea eax,[esp+0xE8] ; push eax ; lea ecx,[esi+0x2A] ; call`)
//
//   count = [this+8] ; target = count - *pN ;                         // `*pN` is read after [this+8]; unsigned arithmetic
//   while (count > target) {                                          // unsigned compare (JBE leaves / JA repeats)
//       count -= 1 ; [this+8] = count ; e = [this] + count*8 ;        // the array base is re-read on every round
//       if (e.tag == 4) ((vtable of [e])[0x28/4])([e]) ;              // slot 10 of the stored object, ECX = the object, no stack argument; its result is dead
//       e.tag = 0 ;
//       count = [this+8] ;                                            // re-read after the call (a callee may change it)
//   }
//   return count ;                                                     // EAX = the last value of [this+8] that was loaded, all of EAX (an `mov eax,[edi+8]` follows the call on every path)
// The slot target of ANY class can sit behind the call, but its result is overwritten by `mov eax,[edi+8]` so the callee-EAX rule does not apply; the slot is assumed to pop nothing.
// Verified in the function lab (tests/lab/FUN_005dd0c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd0c0(void* self, void* /*edx*/, const void* pN) {
    uint32_t count = h2::rd<uint32_t>(self, 8);
    const uint32_t target = count - h2::rd<uint32_t>(pN, 0);
    if (count > target) {
        do {
            const uint32_t base = h2::rd<uint32_t>(self, 0);
            count -= 1u;
            h2::wr<uint32_t>(self, 8, count);
            void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(base + count * 8u));
            if (h2::rd<uint8_t>(e, 4) == 4) h2::vcall<uint32_t>(h2::rdp(e, 0), 10);
            h2::wr<uint8_t>(e, 4, 0);
            count = h2::rd<uint32_t>(self, 8);
        } while (count > target);
    }
    return count;
}

} // namespace h2::impl
