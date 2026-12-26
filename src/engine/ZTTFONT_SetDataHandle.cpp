// ZTTFONT_SetDataHandle -- 0x004C3BB0 -- zttfont.cpp: store the font data handle, resolve it through the resource manager and cache three pointers into the resolved block.
//
//   uint32_t __thiscall ZTTFONT_SetDataHandle(void* this, uint32_t handle);   // RET 4; EAX = the third pointer (r + [r+4] + 0x18)
//
//   [this+0x98] = handle;
//   mgr = [[g_pSysInterface + 0x18A0] + 0x18];                  // g_pSysInterface = 0x006A8C64 (an absolute global read in the original)
//   r = mgr->vf3(handle);                                       // `call [edx+0xC]`: slot 3, ONE stack argument (popped by the callee), result = a pointer to the resolved block
//   [this+0x9C] = 0;
//   p = r + [r+4];  [this+0x9C] = p;                            // `mov ecx,[eax+4] ; add eax,ecx` (full EAX arithmetic: the call result is fully consumed, no callee-EAX issue)
//   q = p + 0x18;   [this+0xA0] = q;                            // [this+0x9C] is read back for the next step (`mov edx,[esi+0x9C]`)
//   [this+0xA4] = q + 20 * [p + 8];                             // `lea ecx,[ecx+ecx*4] ; lea edx,[eax+ecx*4]`
//   return q;
// Receiver class of slot 3 is the object at [[sys+0x18A0]+0x18] (resource manager; class not identified: `receiver unknown slot 3`).
// Verified in the function lab (tests/lab/ZTTFONT_SetDataHandle.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
}

uint32_t __fastcall ZTTFONT_SetDataHandle(void* self, void* /*edx*/, uint32_t handle) {
    h2::wr<uint32_t>(self, 0x98, handle);
    void* const sys = h2::gp(0x006A8C64);
    void* const holder = h2::rdp(sys, 0x18A0);
    void* const mgr = h2::rdp(holder, 0x18);
    const uint32_t r = h2::vcall<uint32_t>(mgr, 3, handle);
    h2::wr<uint32_t>(self, 0x9C, 0);
    uint32_t eax = r + h2::rd<uint32_t>(P(r), 4);
    h2::wr<uint32_t>(self, 0x9C, eax);
    const uint32_t edx = h2::rd<uint32_t>(self, 0x9C);
    eax += 0x18;
    h2::wr<uint32_t>(self, 0xA0, eax);
    const uint32_t k = h2::rd<uint32_t>(P(edx), 8);
    h2::wr<uint32_t>(self, 0xA4, eax + (k * 5u) * 4u);
    return eax;
}

} // namespace h2::impl
