// ZGATE constructor -- 0x0043A5D0 -- construct the base (0x00455100), set the vtable and default fields, call 0x005BBFA0 on the object stored at this+8, clear 48 bytes at +0x19.
//
//   ZGATE* __thiscall ZGATE_ctor(ZGATE* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (`mov eax,esi` before the only RET): a full 32-bit write
//
//   0x00455100(this, a1, a2, a3)                    (__thiscall, RET 12, base constructor; result unused; the original pushes a3, a2, a1 in that order)
//   this+0x49 = 0 (dword)   this+0x18 = 0 (byte)
//   obj = [this+8]                                  (read AFTER the base constructor and after the two stores above: the base constructor sets this field)
//   this+0x00 = 0x006410B0 (vtable)   this+0x51 = 1 (byte)   this+0x4D = 0x41200000 (10.0f)   this+0x58 = 1 (byte)   this+0x57 = 1 (byte)
//   0x005BBFA0(obj, 0x00400000, 0)                  (__thiscall RET 8: ECX = obj, push 0 then push 0x00400000, so the C arguments are (0x00400000, 0); result unused)
//   this+0x53 = 0xFFFFFFFF (dword)
//   `rep stosd` (EAX = 0, ECX = 12, DF clear): 12 dwords of 0 from this+0x19 to this+0x48 (explicit forward dword loop through a volatile pointer, odd start address)
//   return this;
//
// All stores are plain writes at odd offsets (packed structure), in the original's order: everything stored before a call is stored before it here too and the object is re-read
// where the original re-reads it (a callee that writes the object between the calls is therefore seen identically). The callee results are not used (EAX is `this` at the RET).
//
// NOT reproduced (not observable unless an exception propagates out of 0x00455100 / 0x005BBFA0): the MSVC 6 SEH frame (push -1 / push 0x0062C358 / fs:[0] chain, the trylevel store 0
// after the base constructor and the restore of fs:[0] at the end). The lab cannot check what the unwinder would do if a callee threw. The original also spills ECX into a stack slot
// that is never read.
// Verified in the function lab (tests/lab/ZGATE_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGATE_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<void>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x49, 0u);
    wr<uint8_t>(self, 0x18, 0);
    const void* const obj = rdp(self, 0x08);
    wr<uint32_t>(self, 0x00, 0x006410B0u);
    wr<uint8_t>(self, 0x51, 1);
    wr<uint32_t>(self, 0x4D, 0x41200000u);
    wr<uint8_t>(self, 0x58, 1);
    wr<uint8_t>(self, 0x57, 1);
    h2::callThis<void>(0x005BBFA0, obj, 0x00400000u, 0u);
    wr<uint32_t>(self, 0x53, 0xFFFFFFFFu);
    uint8_t* d = static_cast<uint8_t*>(self) + 0x19;
    for (uint32_t n = 12; n != 0; --n) {                       // rep stosd, EAX = 0, DF clear: one dword at a time, forward
        *reinterpret_cast<volatile uint32_t*>(d) = 0u;
        d += 4;
    }
    return self;
}

} // namespace h2::impl
