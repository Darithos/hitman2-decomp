// FUN_0042fd50 -- 0x0042FD50 -- zero a 0x38-byte block: this[0] = 0, then 13 dwords (this+4 .. this+0x38) cleared with `rep stosd`. Returns this.
//
//   void* __thiscall FUN_0042fd50(void* this);      // plain RET, no stack argument (caller 0x0042FF0F: `lea ecx,[esi+0x74] ; call`); EAX = this (`mov eax,edx`, edx = the entry ECX)
//
//   this[0] = 0;  memset(this + 4, 0, 13 * 4);  return this;
//
// ECX is read first (`mov edx,ecx`), so __thiscall. EAX is fully written (`xor eax,eax` then `mov eax,edx`). The original uses EDI (saved/restored), leaves ECX = 0 and EDX = this:
// nothing a caller can observe beyond EAX and the memory.
// Verified in the function lab (tests/lab/FUN_0042fd50.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0042fd50(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    memset(static_cast<uint8_t*>(self) + 4, 0, 13 * 4);
    return self;
}

} // namespace h2::impl
