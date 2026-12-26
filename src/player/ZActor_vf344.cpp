// ZActor vtable slot 344 -- 0x00469A70 -- find the entry for (this->0x4CF, key) in a 4-entry table at this+0x4D3, else look one up through the object table at this+0x4BB.
//
//   uint32_t __thiscall ZActor_vf344(ZActor* this, uint32_t key);           // RET 4; EAX = pointer into this (found), 0 (this->0x4CF == 0), or the result of 0x00463580
//
// id = this->0x4CF;
// if (id == 0) { this.vf9(); return 0; }                                    // (the vf9 result is not used)
// for (i = 0; i < 4; ++i) {                                                  // entries of 16 bytes at this+0x4D3: {+0 id, +4 key, +8 used, +12 ...}
//     e = this + 0x4D3 + 16*i;
//     if (e[8] != 0 && e[0] == id && e[4] == key) return this + 0x4DB + 16*i;      // the pointer to the entry's third dword  (the tests are evaluated in this order)
// }
// return callThis(0x00463580, *(uint32_t*)(this + 0x4BB + 4*id), key);      // `mov ecx,[ecx+esi*4+0x4BB]`: the callee is  `lea ecx,[ecx+key*8+4]; return *ecx ? ecx : 0`, RET 4 (all paths define EAX)
// Verified in the function lab (tests/lab/ZActor_vf344.cpp), direct call 0x00463580 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf344(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t id = rd<uint32_t>(self, 0x4CF);
    if (id == 0) {
        h2::vcall<void>(self, 9);
        return 0u;
    }
    for (uint32_t i = 0; i < 4; ++i) {
        const uintptr_t e = 0x4D3 + 16 * i;
        if (rd<uint32_t>(self, e + 8) != 0 && rd<uint32_t>(self, e) == id && rd<uint32_t>(self, e + 4) == key)
            return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self) + 0x4DB + 16 * i);
    }
    const uint32_t obj = rd<uint32_t>(self, static_cast<uintptr_t>(0x4BB + id * 4));      // 32-bit wrap-around as in `[ecx + esi*4 + 0x4BB]`
    return h2::callThis<uint32_t>(0x00463580, reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), key);
}

} // namespace h2::impl
