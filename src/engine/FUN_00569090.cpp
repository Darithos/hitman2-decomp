// FUN_00569090 -- 0x00569090 -- (hm2_event_translators.cpp) set the variant to 1: `if (state != 0 && state != 1) g_pInt3Handler(); this->value = arg; this->state = 1; return this;`.
//
//   void* __thiscall FUN_00569090(void* this, uint32_t value);        // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   st = [this+4];
//   if (st != 0 && st != 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test ; jz int3 ; call eax` : no argument pushed, the result is dead (EAX is overwritten below)
//   [this+0] = value;  [this+4] = 1;  return this;                       // execution continues after the INT3 too (the int3 byte falls into the common tail); the value is re-read from [esp+8]
//
// Same handler assumption as CBar_dtor_CBar (a `void(*)()` that reads no register and no stack argument; the original enters it with ECX = this). Global: 0x006A8C88 (read, only on the mismatch path).
// The size includes the INT3. Verified in the function lab (tests/lab/FUN_00569090.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00569090(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t st = h2::rd<uint8_t>(self, 4);
    if (st != 0u && st != 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    h2::wr<uint32_t>(self, 0, value);
    h2::wr<uint8_t>(self, 4, 1);
    return self;
}

} // namespace h2::impl
