// ZBoid vtable slot 209 -- 0x004F7AC0 -- ray-cast from the position stored in the boid's geometry down by 200 units (vec {x, y + const, z}, direction {0,-1,0} * 200) through the world; on a hit store the
// hit point at this+0x137, tell the geometry object (vf29) and call this.vf208(0, 1.0f, 0).
//
//   uint32_t __thiscall ZBoid_vf209(ZBoid* this);        // plain RET; EAX: see below
//
// Frame of the original: `sub esp,0x70`: a 0x70-byte query record Q at F (F = entry ESP - 0x70) that is handed to a virtual call. Q+0x34 = 1.0f, Q+0x44 = 0, Q+0x6C = 1 come from 0x005C5CC0(Q)
// (`mov eax,ecx`, plain RET); every other byte is uninitialised stack garbage in the original (zero here, the record is a bit larger than 0x70 for safety).
//   0x005C5CC0(Q);  geo = this->0x12B;  Q+0x6C = 0;  p = geo->8;
//   Q[0] = p->0x24;  Q[1] = p->0x28;  Q[3] = p->0x2C;                   // raw dwords: Q+0 (x), Q+4 (y, goes through the x87 below), Q+8 (z)
//   Q+4 = float( float(Q+4) + double [0x00645E40] );                    // FLD m32 ; FADD m64 ; FSTP m32   (x87: __asm, precision control is the game's)
//   Q+0x0C = {0, -1.0f, 0};   0x005C1EF0(Q+0x0C, 200.0f(0x43480000));   // direction vector, scaled in place: __thiscall, 1 stack arg (float bits), RET 4, pure x87; real callee, not mocked
//   world = g_pSysInterface->0x98->0xAD8;                               // global POINTER read unchecked (g_pSysInterface); the geometry/room root object
//   ok = world.vf177(&Q, 0, 1, -1, 1, 0);                               // call [vt+0x2C4], 6 stack args (RET 0x18); only AL is tested; the callee's full EAX is returned on a miss
//   if (!(ok & 0xFF)) return ok;                                        // EAX = the vf177 result (for the real ZTreeGroup/ZROOM 0x00456080 `xor al,al` on top of [this+8])
//   this->0x137 = {Q+0x28, Q+0x2C, Q+0x30} (raw dwords);
//   geo2 = this->0x12B  (RE-READ: the vf177 callee could change it);  geo2.vf29(this+0x137);          // call [vt+0x74], 1 stack arg
//   return this.vf208(0, 0x3F800000, 0);                                // call [vt+0x340] (the vtable of `this` is re-read), 3 stack args (RET 0xC); its result is returned
//
// EAX AT THE RET: the result of the last call on every path (vf177 on a miss, vf208 on a hit); the vf29 result is dropped. Callee-EAX: both callees start by writing EAX (0x00456080 is
// `mov eax,[ecx+8]` first; the only slot-208 target of the ZBoid family is ZBoid_vf208 0x004F7700, `mov eax,[esp+8]` first), so entry EAX never leaks and plain calls return the original's EAX.
// Global read: 0x006A8C64 (pointer). 0x00645E40 is a .rdata constant (a double), read with h2::g (not a fixture). Verified in the function lab (tests/lab/ZBoid_vf209.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf209(void* self, void* /*edx*/) {
    alignas(16) uint8_t q[0x80] = {};                           // the original's record: 0x70 bytes (+ safety margin)
    uint8_t* const Q = q;
    h2::callThis<uint32_t>(0x005C5CC0, Q);
    const void* const geo = h2::rdp(self, 0x12B);
    h2::wr<uint8_t>(Q, 0x6C, 0u);
    const void* const p = h2::rdp(geo, 8);
    h2::wr<uint32_t>(Q, 0, h2::rd<uint32_t>(p, 0x24));
    h2::wr<uint32_t>(Q, 4, h2::rd<uint32_t>(p, 0x28));
    {
        const double k = h2::g<double>(0x00645E40);
        uint8_t* const y = Q + 4;
        __asm {
            mov   eax, y
            fld   dword ptr [eax]
            fadd  qword ptr [k]
            fstp  dword ptr [eax]
        }
    }
    h2::wr<uint32_t>(Q, 8, h2::rd<uint32_t>(p, 0x2C));
    h2::wr<uint32_t>(Q, 0x0C, 0u);
    h2::wr<uint32_t>(Q, 0x10, 0xBF800000u);
    h2::wr<uint32_t>(Q, 0x14, 0u);
    h2::callThis<uint32_t>(0x005C1EF0, Q + 0x0C, 0x43480000u);
    void* const world = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    const uint32_t ok = h2::vcall<uint32_t>(world, 177, static_cast<void*>(Q), 0u, 1u, 0xFFFFFFFFu, 1u, 0u);
    if ((ok & 0xFFu) == 0u) return ok;
    uint8_t* const hit = static_cast<uint8_t*>(self) + 0x137;
    const uint32_t hx = h2::rd<uint32_t>(Q, 0x28);
    const uint32_t hy = h2::rd<uint32_t>(Q, 0x2C);
    const uint32_t hz = h2::rd<uint32_t>(Q, 0x30);
    h2::wr<uint32_t>(hit, 0, hx);
    h2::wr<uint32_t>(hit, 4, hy);
    h2::wr<uint32_t>(hit, 8, hz);
    h2::vcall<uint32_t>(h2::rdp(self, 0x12B), 29, static_cast<void*>(hit));
    return h2::vcall<uint32_t>(self, 208, 0u, 0x3F800000u, 0u);
}

} // namespace h2::impl
