// FUN_005b5a70 -- 0x005B5A70 -- return -1, popping three stack arguments it never reads (census r1225 row; a vtable slot only: the dword 0x0065F45C inside
// the table the prep lists, 0x0065F418; no direct caller).
//
//   uint32_t __thiscall FUN_005b5a70(void* this, uint32_t, uint32_t, uint32_t);   // RET 0xC; ECX is NOT read; EAX = 0xFFFFFFFF (`or eax,0xffffffff`)
//
// Convention from the bytes: `or eax,-1 ; ret 0xc` reads nothing; three stack dwords are popped. Stdcall form with unread placeholders.
// Verified in the function lab (tests/lab/FUN_005b5a70.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005b5a70(void* /*ecx*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
