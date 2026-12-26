// FUN_00424c40 -- 0x00424C40 -- (enginedatabase.cpp) a constant virtual getter: `mov eax,8 ; ret`.
// Referenced only as slot 3 of two vtables: 0x0063F4C0 (dword 0x0063F4CC; stored by the constructors at 0x004207D3 / 0x00420CB9, `mov dword ptr [esi],0x0063F4C0`)
// and 0x0063F4D8 (dword 0x0063F4E4; stored at 0x0042074A / 0x00420C2C / 0x00424CBD / 0x004250ED): slot = (0x0063F4CC - 0x0063F4C0) / 4 = (0x0063F4E4 - 0x0063F4D8) / 4 = 3.
// No direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_00424c40(void* this);       // plain RET, no stack argument, ECX not read
//
// EAX = 8 (the whole EAX is written). Verified in the function lab (tests/lab/FUN_00424c40.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00424c40(void* /*ecx*/, void* /*edx*/) {
    return 8u;
}

} // namespace h2::impl
