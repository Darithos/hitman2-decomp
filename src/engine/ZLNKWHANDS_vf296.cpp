// ZLNKWHANDS vtable slot 296 -- 0x0045B730 -- query on the embedded sub-object at this+0x293: true when its first byte is non-zero AND its signed dword at +0x35 is not negative.
//
//   uint32_t __thiscall ZLNKWHANDS_vf296(ZLNKWHANDS* this);        // plain RET; EAX = exactly 0 or 1 (full EAX written: `mov eax,1` / `xor eax,eax`)
//
// p = this + 0x293                              (`lea esi,[ecx+0x293]`; both calls use ECX = p)
// if (AL(0x0046FE10(p)) == 0) return 0;         (that callee is `mov al,[ecx]; ret`: only AL is defined, so only AL is tested; the rest of its EAX is junk and is NOT used)
// if (AL(0x0046FE30(p)) != 0) return 0;         (that callee is `mov eax,[ecx+0x35]; test eax,eax; setl al; ret`: AL = (int32 at p+0x35 < 0); again only AL is tested)
// return 1;
//
// Neither callee result reaches EAX (the original ends with `mov eax,1` / `xor eax,eax`), so no entry-EAX handling is needed; the result is a full uint32_t 0/1, never a bool.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf296.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf296(void* self, void* /*edx*/) {
    const void* p = static_cast<const uint8_t*>(self) + 0x293;
    if ((h2::callThis<uint32_t>(0x0046FE10, p) & 0xFFu) == 0u) return 0u;
    if ((h2::callThis<uint32_t>(0x0046FE30, p) & 0xFFu) != 0u) return 0u;
    return 1u;
}

} // namespace h2::impl
