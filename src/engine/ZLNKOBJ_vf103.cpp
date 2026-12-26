// ZLNKOBJ vtable slot 103 -- 0x0047C5A0 -- reset the link state of this object: notify the manager at g_pSysInterface+0x170C and shuffle the saved dwords at this+0x71..0x80.
//
//   uint32_t __thiscall ZLNKOBJ_vf103(ZLNKOBJ* this);            // plain RET; EAX = the dword at this+0x71 (read after the second virtual call, before it is cleared)
//
// this.vf181(0);                                                 // vtable +0x2D4, 1 stack arg (0), result ignored
// mgr = [0x006A8C64]->0x170C;                                    // g_pSysInterface (global POINTER, used unchecked), mgr = the object stored at +0x170C: TESTED against null
// if (mgr != 0) mgr.vf23(this);                                  // vtable +0x5C, 1 stack arg = this
// this->0x5C = 0; this->0x60 = 0;
// this.vf194();                                                  // vtable +0x308, no stack args
// c = this->0x79; a = this->0x71; d = this->0x7D;                // unaligned dwords (read in this order)
// this->0x64 = c; b = this->0x75; this->0x71 = 0; this->0x75 = 0;
// this->0x68 = d; this->0x5C = a; this->0x60 = b;
// return a;                                                      // EAX = a = the old this->0x71 (mov eax,[esi+0x71]; the last write to EAX)
// Callee-EAX: no callee result reaches EAX (the three calls' results are ignored; EAX is reloaded after the last one).
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZLNKOBJ_vf103.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf103(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 181, 0u);
    void* const mgr = h2::rdp(h2::gp(0x006A8C64), 0x170C);
    if (mgr != nullptr) h2::vcall<uint32_t>(mgr, 23, self);
    h2::wr<uint32_t>(self, 0x5C, 0u);
    h2::wr<uint32_t>(self, 0x60, 0u);
    h2::vcall<uint32_t>(self, 194);
    const uint32_t c = h2::rd<uint32_t>(self, 0x79);
    const uint32_t a = h2::rd<uint32_t>(self, 0x71);
    const uint32_t d = h2::rd<uint32_t>(self, 0x7D);
    h2::wr<uint32_t>(self, 0x64, c);
    const uint32_t b = h2::rd<uint32_t>(self, 0x75);
    h2::wr<uint32_t>(self, 0x71, 0u);
    h2::wr<uint32_t>(self, 0x75, 0u);
    h2::wr<uint32_t>(self, 0x68, d);
    h2::wr<uint32_t>(self, 0x5C, a);
    h2::wr<uint32_t>(self, 0x60, b);
    return a;
}

} // namespace h2::impl
