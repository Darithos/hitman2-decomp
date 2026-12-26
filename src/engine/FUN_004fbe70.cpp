// FUN_004fbe70 -- 0x004FBE70 -- a vtable method (data ref 0x0065563C, a CLevelControl23 slot): when the low word of its argument equals the word at this+0x76, look up an object through
// the engine (`[g_pSysInterface]+0x98` . 0x00424330(this+0x72)) and, when found, hand it to the object at this+0x6E through vtable slot 72 (+0x120). Always returns 0.
//
//   uint32_t __thiscall FUN_004fbe70(void* this, uint32_t id, uint32_t unused);     // RET 8; EAX = 0 (`xor eax,eax` on every path, all of EAX); the second argument is not read
//
//   if ((uint16_t)id == (uint16_t)[this+0x76]) {                                    // `mov ax,[esp+4]` ; `cmp ax,[esi+0x76]`: 16-bit compare, the upper half of the argument is ignored
//       key = [this+0x72];                                                          // read BEFORE the global
//       r = 0x00424330([[0x006A8C64]+0x98], key);                                   // __thiscall, ONE stack argument (a tail jmp into 0x00428470 = `ret 4`); the result is tested, so it is a full EAX
//       if (r != 0) {                                                               // `test eax,eax ; jz`
//           obj = [this+0x6E];  w = (uint16_t)[this+0x78];                          // `movzx esi,word ptr [esi+0x78]`
//           obj.vf72(r, w, 0);                                                      // call [vt+0x120], THREE stack arguments pushed 0, w, r (r = first); result dead
//       }
//   }
//   return 0;
//
// Globals: 0x006A8C64 (g_pSysInterface, a pointer, read once and only on the compare-equal path). The vf72 receiver is read from the object (this+0x6E), the vtable pointer inside the call.
// The slot-72 arity (RET 12) is read from the sibling function 0x00506FB0 (`push ebx ; push 0x23c ... call 0x004206E0 ; push eax ; push edi ; call [esi+0x120] ; ret 8`: 3 arguments).
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, first stack argument read at [esp+4], `ret 8`).
// Verified in the function lab (tests/lab/FUN_004fbe70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004fbe70(void* self, void* /*edx*/, uint32_t id, uint32_t /*unused*/) {
    if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x76)) {
        const uint32_t key = h2::rd<uint32_t>(self, 0x72);
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, key);
        if (r != 0u) {
            void* const obj = h2::rdp(self, 0x6E);
            const uint32_t w = h2::rd<uint16_t>(self, 0x78);
            h2::vcall<uint32_t>(obj, 72, r, w, 0u);
        }
    }
    return 0u;
}

} // namespace h2::impl
