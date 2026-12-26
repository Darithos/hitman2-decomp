// FUN_00429950 -- 0x00429950 -- geombuffer.cpp (module guess, census r1225): a virtual getter: stores the dword at this+0x31 through its pointer argument and returns
// the dword at this+0x35 (two adjacent unaligned fields of a packed class).
//
//   uint32_t __thiscall FUN_00429950(void* this, uint32_t* out);   // RET 4; ECX read first; EAX = [this+0x35] (all 32 bits)
//
//   *out = [this+0x31]; return [this+0x35];      // the +0x35 load comes AFTER the store (an `out` that overlaps this+0x35 changes the result)
//
// Referenced from slots of the tables at 0x0063F598 / 0x0063F5F8 and the dword at 0x0063F604 (vtables of the geombuffer module); no direct caller. Convention from
// the bytes: ECX read before written, RET 4, [esp+4] read as a pointer. EDX is clobbered by the original (`mov edx,[esp+4]`): scratch, no caller can rely on it.
// Size 15 (capstone: 0x00429950..0x0042995E, ends in `ret 4`). Verified in the function lab (tests/lab/FUN_00429950.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429950(void* self, void* /*edx*/, uint32_t* out) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x31);
    *out = v;
    return h2::rd<uint32_t>(self, 0x35);
}

} // namespace h2::impl
