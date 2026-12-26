// ZCONTROL vtable slot 105 -- 0x004BF0A0 -- a pure forwarder: tail-jump to 0x0043F9A0 with the same `this` and the same five stack arguments.
//
//   uint32_t __thiscall ZCONTROL_vf105(ZCONTROL* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);    // RET 0x14 (the callee's)
//
// The original loads the 5th argument into EAX and stores it back unchanged, then `jmp 0x0043F9A0`: 5 stack arguments, `this` in ECX; the callee ends with `mov eax,edi` (the result
// of its inner 0x0043C8D0 call, written in full), so the function returns the callee's EAX. The arguments are passed on as raw dwords.
// Verified in the function lab (tests/lab/ZCONTROL_vf105.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf105(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    return h2::callThis<uint32_t>(0x0043F9A0, self, a1, a2, a3, a4, a5);
}

} // namespace h2::impl
