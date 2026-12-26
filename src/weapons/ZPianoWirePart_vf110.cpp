// ZPianoWirePart vtable slot 110 -- 0x00504FE0 -- serialize helper: notify 0x0047E340, and when the stream is in mode 3 pass the part's data (this+0x19) to the stream.
//
//   uint32_t __thiscall ZPianoWirePart_vf110(ZPianoWirePart* this, void* a1);   // RET 4; EAX = the result of the LAST call (0x005BF900 on a1), see below
//
// 0x0047E340(this, a1)          -- __thiscall stub (`ret 4`), ECX = this at the call; result ignored
// k = 0x005BF8E0(a1)            -- __thiscall on a1, no stack arguments; only AL (CMP AL,3) is tested
// if (AL(k) == 3) k = 0x005C0460(a1, this + 0x19, 1)  -- __thiscall on a1, 2 stack arguments (pointer to this+0x19, then 1)
// return 0x005BF900(a1)         -- __thiscall on a1, no stack arguments
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the previous call (nothing touches EAX between them): 0x005C0460's when AL(k) == 3, else the
// 0x005BF8E0 result k (both callees write all of EAX before their ret). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZPianoWirePart_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZPianoWirePart_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZPianoWirePart_vf110(void* self, void* /*edx*/, void* a1) {
    h2::callThis<uint32_t>(0x0047E340, self, a1);
    uint32_t k = h2::callThis<uint32_t>(0x005BF8E0, a1);                      // full EAX kept: it is the entry EAX of 0x005BF900 on the not-3 path
    if ((k & 0xFFu) == 3u) k = h2::callThis<uint32_t>(0x005C0460, a1, static_cast<const void*>(static_cast<const uint8_t*>(self) + 0x19), 1u);
    return ZPianoWirePart_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), k);
}

} // namespace h2::impl
