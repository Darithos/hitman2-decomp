// FUN_0059bed0 -- 0x0059BED0 -- (timeslicing.h) store three dwords: the value in EDX and the two stack arguments.
//
//   uint32_t __fastcall FUN_0059bed0(void* self /*ECX*/, uint32_t a /*EDX*/, uint32_t b, uint32_t c);      // RET 8: TRUE register convention, ECX and EDX are both inputs
//
//   [this+0] = a;  [this+4] = b;  [this+8] = c;  return b;      // EAX = the first stack argument (`mov eax,[esp+4]` is the last write to EAX)
//
// The two stack arguments are popped by the callee (RET 8), so the __fastcall(ECX, EDX, 2 stack args) shape matches exactly; no caller shown to need a different reading (no direct xref used here).
// Verified in the function lab (tests/lab/FUN_0059bed0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_0059bed0(void* self, uint32_t a, uint32_t b, uint32_t c) {
    wr<uint32_t>(self, 0x0, a);
    wr<uint32_t>(self, 0x4, b);
    wr<uint32_t>(self, 0x8, c);
    return b;
}

} // namespace h2::impl
