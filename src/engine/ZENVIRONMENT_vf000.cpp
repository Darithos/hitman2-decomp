// ZENVIRONMENT vtable slot 0 -- 0x0043A370 -- call three setters of the object at this->8: two with the address of a zeroed 3-dword vector, one with 0.
//
//   uint32_t __thiscall ZENVIRONMENT_vf000(ZENVIRONMENT* this);      // plain RET; EAX = the result of the LAST call, 0x005BBCC0 (NOT void)
//
// v[3] = {0, 0, 0};                      (12-byte local of the original: `sub esp, 0xC`; the address of it is passed to the first two callees)
// 0x005BBD00(this->8, &v)                (__thiscall, RET 4)
// 0x005BA9B0(this->8, &v)                (__thiscall, RET 4)
// return 0x005BBCC0(this->8, 0)          (__thiscall, RET 4; its EAX stays in EAX through `pop esi; add esp, 0xC; ret`)
// this->8 is RE-READ from memory before every call (`mov ecx,[esi+8]`; the callees may change it); the results of the first two calls are ignored.
// Verified in the function lab (tests/lab/ZENVIRONMENT_vf000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZENVIRONMENT_vf000(void* self, void* /*edx*/) {
    uint32_t v[3] = {0u, 0u, 0u};                                      // 12 bytes = the original's whole local frame region
    h2::callThis<uint32_t>(0x005BBD00, rdp(self, 8), &v[0]);
    h2::callThis<uint32_t>(0x005BA9B0, rdp(self, 8), &v[0]);
    return h2::callThis<uint32_t>(0x005BBCC0, rdp(self, 8), 0u);
}

} // namespace h2::impl
