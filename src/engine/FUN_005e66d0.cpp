// FUN_005e66d0 -- 0x005E66D0 -- resolve the value (this->0x84)->0x34 through 0x005E7880 and store the result in this->0x94; returns it.
//
//   uint32_t __thiscall FUN_005e66d0(void* this);      // plain RET, no stack argument (one caller, 0x005D7A1F, EAX unused there but returned in full anyway)
//
//   v = 0x005E7880(ECX = this, [[this+0x84]+0x34]) ;   // __thiscall, one stack argument (RET 4), EAX written in full on every path
//   [this+0x94] = v ;
//   return v ;
//
// Verified in the function lab (tests/lab/FUN_005e66d0.cpp, 0x005E7880 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e66d0(void* self, void* /*edx*/) {
    void* const t = h2::rdp(self, 0x84);
    const uint32_t a = h2::rd<uint32_t>(t, 0x34);
    const uint32_t v = h2::callThis<uint32_t>(0x005E7880, self, a);
    h2::wr<uint32_t>(self, 0x94, v);
    return v;
}

} // namespace h2::impl
