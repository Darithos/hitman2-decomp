// ZHM2SniperCamera_Initialize -- 0x004F3C30 -- copies four fields of the init record `rec` into the sniper camera, calls its setup, tells the camera (virtual slot 155) and resolves two geometry
// references through the engine object of the system interface.
//
//   uint32_t __thiscall ZHM2SniperCamera_Initialize(ZHM2SniperCamera* this, const uint32_t* rec, uint32_t ref2);   // RET 8; EAX = ref2 == 0 ? 0 : the result of the last 0x00424330 call
//
// this->0x1E0 = rec[1]; this->0x1E4 = rec[2]; this->0x1E8 = rec[3]; this->0x1F0 = rec[4];
// callThis(0x004F3420, this, 0);                                  // RET 4
// this.vf155(this->0x1E0);                                        // slot 155 = [eax+0x26C] of the stored vtable 0x006548C8 (ZHM2SniperCamera); pops 1 in the whole ZHM2SniperCamera family (tools/audit)
// o = 0x00424330([g_pSysInterface+0x98], this->0x1E4);            // GeomRefToPtr (thunk of RET 4)
// if (o) this->0x1DC = o.vf20(0x4B455953);                        // slot 20 = [edx+0x50], 1 stack arg; the receiver is a geometry object of unknown class (receiver unknown slot 20)
// if (ref2) return 0x00424330([g_pSysInterface+0x98] re-read, ref2);  else EAX = ref2 = 0  (`mov eax,[esp+0xc] ; test eax,eax ; jz ret` -- EAX holds ref2 at the jump)
//
// Callee-EAX: 0x00424330 -> 0x00428470 writes the full EAX on both its paths (0, or [eax+0x54]), so the plain call keeps the result. The virtual call results never reach EAX.
// Global read: g_pSysInterface 0x006A8C64 twice (pointer, unchecked; re-read before the second 0x00424330 call as in the original).
// Verified in the function lab (tests/lab/ZHM2SniperCamera_Initialize.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2SniperCamera_Initialize(void* self, void* /*edx*/, const void* rec, uint32_t ref2) {
    h2::wr<uint32_t>(self, 0x1E0, h2::rd<uint32_t>(rec, 4));
    h2::wr<uint32_t>(self, 0x1E4, h2::rd<uint32_t>(rec, 8));
    h2::wr<uint32_t>(self, 0x1E8, h2::rd<uint32_t>(rec, 0xC));
    h2::wr<uint32_t>(self, 0x1F0, h2::rd<uint32_t>(rec, 0x10));
    h2::callThis<uint32_t>(0x004F3420, self, 0u);
    h2::vcall<uint32_t>(self, 155, h2::rd<uint32_t>(self, 0x1E0));
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, engine, h2::rd<uint32_t>(self, 0x1E4))));
    if (o) h2::wr<uint32_t>(self, 0x1DC, h2::vcall<uint32_t>(o, 20, 0x4B455953u));
    if (ref2 == 0) return 0u;
    const void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, engine2, ref2);
}

} // namespace h2::impl
