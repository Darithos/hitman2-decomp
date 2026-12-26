// FUN_004f0eb0 -- 0x004F0EB0 -- hm2scopecamera.cpp: scope-camera teardown. Resolves the geometry reference this+0x76 and, when it exists, tells the system sub-object [g_pSysInterface+0x170C] about it (slot 34),
// calls slot 142 on it and 0x004EB980(1), sets this+0x1AB = 1; then releases the two owned objects this+0x92 and this+0x8E through 0x00592AF0 and clears the byte [this+0x186]->0x1166.
//
//   uint32_t __thiscall FUN_004f0eb0(void* this);        // plain RET, no stack argument; EAX = [this+0x186] when this+0x8E was set, else 0 (the loaded [this+0x8E] value that equalled EBX = 0)
//
// r = 0x00424330([g_pSysInterface+0x98], this->0x76);                          // GeomRefToPtr (RET 4)
// if (r) { [g_pSysInterface+0x170C].vf34(r);  r.vf142();  0x004EB980(r, 1);  this->0x1AB = 1; }      // slot 34 = [eax+0x88] (1 stack arg), slot 142 = [edx+0x238] (no args); 0x004EB980 RET 4
// if (this->0x92) { 0x00592AF0(this, this->0x92);  this->0x92 = 0; }          // 0x00592AF0: RET 4, ECX = this loaded (`mov ecx,esi`) but the callee reads only the stack argument; ECX kept faithfully
// v = this->0x8E;  P = this->0x186 (re-read);
// if (v) { 0x00592AF0(this, v);  P = this->0x186;  this->0x8E = 0;  P->0x1166 = 0 (byte);  return P; }   else { P->0x1166 = 0;  return 0; }
//
// Callee-EAX: 0x00424330 -> 0x00428470 writes the full EAX on both paths (0 / [eax+0x54]); the virtual and 0x592AF0 / 0x4EB980 results never reach EAX (EAX is reloaded from memory afterwards).
// Receivers: [g_pSysInterface+0x170C] (system sub-object, unknown class) slot 34; r slot 142 (geometry object, unknown class): `receiver unknown slot 34 / 142`.
// Global read: g_pSysInterface 0x006A8C64 twice (pointer, unchecked). Verified in the function lab (tests/lab/FUN_004f0eb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004f0eb0(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x76);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, engine, ref);
    const void* const robj = reinterpret_cast<const void*>(static_cast<uintptr_t>(r));
    if (r != 0) {
        const void* const sub = h2::rdp(h2::gp(0x006A8C64), 0x170C);
        h2::vcall<uint32_t>(sub, 34, r);
        h2::vcall<uint32_t>(robj, 142);
        h2::callThis<uint32_t>(0x004EB980, robj, 1u);
        h2::wr<uint8_t>(self, 0x1AB, 1);
    }
    const uint32_t a = h2::rd<uint32_t>(self, 0x92);
    if (a != 0) {
        h2::callThis<uint32_t>(0x00592AF0, self, a);
        h2::wr<uint32_t>(self, 0x92, 0u);
    }
    const uint32_t b = h2::rd<uint32_t>(self, 0x8E);
    if (b == 0) {
        void* const p = h2::rdp(self, 0x186);
        h2::wr<uint8_t>(p, 0x1166, 0);
        return 0u;
    }
    h2::callThis<uint32_t>(0x00592AF0, self, b);
    void* const p = h2::rdp(self, 0x186);
    h2::wr<uint32_t>(self, 0x8E, 0u);
    h2::wr<uint8_t>(p, 0x1166, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
