// LoadZShotActivateList(ZLoadGame&) -- 0x0041C280 -- read the ZShot activate list globals from the load object.
//
//   uint32_t __fastcall _LoadZShotActivateList__YIXAAVZLoadGame___Z(ZLoadGame* load);   // plain RET; EAX = the result of the last operator>> (the load object)
//
// A __fastcall free function (mangled ?LoadZShotActivateList@@YIXAAVZLoadGame@@@Z): ECX = the load object, nothing on the stack.
//   load.vf6(0x006A8350, 0x20);                // raw read of 0x20 bytes into the global at 0x6A8350
//   ZLoadGame::operator>>(load, 0x006A834C);   // 0x0042BDE0, __thiscall, RET 4
//   return ZLoadGame::operator>>(load, 0x006A8348);   // the last call's result stays in EAX: callers may read it
// Verified in the function lab (tests/lab/_LoadZShotActivateList__YIXAAVZLoadGame___Z.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall _LoadZShotActivateList__YIXAAVZLoadGame___Z(void* self, void* /*edx*/) {
    h2::vcall<void>(self, 6, 0x006A8350u, 0x20u);
    h2::callThis<void>(0x0042BDE0, self, 0x006A834Cu);
    return h2::callThis<uint32_t>(0x0042BDE0, self, 0x006A8348u);
}

} // namespace h2::impl
