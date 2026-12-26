// ZPlayer vtable slot 346 -- 0x0045EFE0 -- append one dword to the player's 256-entry list (count at this+0x5AD, entries from this+0x5B1); a full list calls the assert handler first.
//
//   uint32_t __thiscall ZPlayer_vf346(ZPlayer* this, uint32_t value);        // RET 4; EAX: see below
//
// eax = *(uint32_t*)(this + 0x5AD) + 1;
// if (eax > 0x100) {                                  // cmp eax,0x100 / jbe: UNSIGNED, so a count of 0xFFFFFFFF (eax wraps to 0) passes
//     h = [0x006A8C88];                               // g_pInt3Handler (global read only on this path)
//     if (h) eax = h(); else { INT3; eax = 0 (= h); }// `call eax` (EAX = h at the call) / INT3 and continue; both resume at the store below
// }
// n = *(uint32_t*)(this + 0x5AD);                     // RE-READ from memory (a handler may have changed it)
// *(uint32_t*)(this + 0x5B1 + n*4) = value;           // 32-bit address arithmetic, NO bounds check: n >= 0x100 writes past the array (the assert does not stop the store)
// *(uint32_t*)(this + 0x5AD) += 1;                    // inc dword ptr [esi+0x5AD] (re-reads the count: a store at n = 0xFFFFFFFF lands on the count itself, giving value+1)
// return eax;
// EAX AT THE RET: the first (count + 1) on the normal path, the handler's EAX (or h when it returns without writing EAX; 0 after the INT3) on the assert path. Nothing after sets EAX.
// The handler call goes through a naked helper with EAX = h at the call (callee-EAX rule). Global read: 0x006A8C88.
// Unchecked by the lab: the real handler (mocked) and counts >= 0x10A (the lab object ends there; the original would simply run on into whatever follows the object).
// Verified in the function lab (tests/lab/ZPlayer_vf346.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall ZPlayer_vf346_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZPlayer_vf346(void* self, void* /*edx*/, uint32_t value) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x5AD) + 1u;
    if (eax > 0x100u) {
        eax = ZPlayer_vf346_Int3Handler(h2::g<uint32_t>(0x006A8C88));
    }
    const uint32_t n = h2::rd<uint32_t>(self, 0x5AD);
    h2::wr<uint32_t>(self, 0x5B1u + n * 4u, value);
    h2::wr<uint32_t>(self, 0x5AD, h2::rd<uint32_t>(self, 0x5AD) + 1u);
    return eax;
}

} // namespace h2::impl
