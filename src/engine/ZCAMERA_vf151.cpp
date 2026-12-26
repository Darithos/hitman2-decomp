// ZCAMERA::vf151 -- 0x004354E0 -- push this camera's state into another object: query it (vf48 / vf45 / vf44), feed this's vf150, then update and hand it over (vf146).
//
//   uint32_t __thiscall ZCAMERA_vf151(ZCAMERA* this, void* o, uint32_t unused);                       // RET 8; RETURNS the raw result of this.vf146(o) (EAX; callers use it); the second argument is not read
//
// vt = this's vtable (read first);  f = o.vf48() (float, stored once with fstp dword ptr [esp]);  r45 = o.vf45();  r44 = o.vf44();     (none of the three takes an argument)
// vt[150](this, this->0x58, this->0x60, this->0x64, r44, r45, f);                    // SIX arguments: the real 0x00430C30 is RET 0x18
// 2026-11-18: read before as vf45(f), vf44(r45), vf150(4 args). Same pops in total and plain C++ calls, so the stack bytes happened to be the original's; found by
// tools/audit_mock_pops.py (the mock for slot 150 popped 4, the real target pops 6).
// if (this->0x185 != this->0x181 /* float compare, NaN counts as different */) { this->0x185 = this->0x181 (raw);  o->0x11 = 1; }
// o->0x12 = this->0x181 (raw dword);  o->0x11 |= this->0x189;  this->0x189 = 0;  o->0x130 = this->0x18A (raw dword);
// r146 = this.vf146(o);  o->0x11 = 0;  return r146;       (EAX at the RET is the result of that last call: the earlier FNSTSW AX / MOV AL are overwritten by it)
// (all the fields are unaligned; the float result of vf48 is passed on as a float.) Verified in the function lab (tests/lab/ZCAMERA_vf151.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf151(void* self, void* /*edx*/, void* o, uint32_t /*unused*/) {
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const float f = h2::vcall<float>(o, 48);
    uint32_t fbits;
    std::memcpy(&fbits, &f, 4);
    const uint32_t r45 = h2::vcall<uint32_t>(o, 45);
    const uint32_t r44 = h2::vcall<uint32_t>(o, 44);
    reinterpret_cast<void(__thiscall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(vt[150])(self, rd<uint32_t>(self, 0x58), rd<uint32_t>(self, 0x60), rd<uint32_t>(self, 0x64), r44, r45, fbits);
    if (!(rd<float>(self, 0x185) == rd<float>(self, 0x181))) {
        wr<uint32_t>(self, 0x185, rd<uint32_t>(self, 0x181));
        wr<uint8_t>(o, 0x11, 1);
    }
    const uint32_t v = rd<uint32_t>(self, 0x181);
    uint8_t flags = rd<uint8_t>(o, 0x11);
    wr<uint32_t>(o, 0x12, v);
    flags = static_cast<uint8_t>(flags | rd<uint8_t>(self, 0x189));
    wr<uint8_t>(o, 0x11, flags);
    const uint32_t pos = rd<uint32_t>(self, 0x18A);
    wr<uint8_t>(self, 0x189, 0);
    wr<uint32_t>(o, 0x130, pos);
    const uint32_t r146 = h2::vcall<uint32_t>(self, 146, static_cast<const void*>(o));
    wr<uint8_t>(o, 0x11, 0);
    return r146;
}

} // namespace h2::impl
