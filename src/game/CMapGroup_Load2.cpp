// CMapGroup_Load2 -- 0x005431E0 (ingamemap.cpp; slot 7 of the vtable 0x0065B4E0 that the constructor stores (the only `mov [reg],0x0065B4E0` in the exe, file offset 0x1431AD); no direct caller) -- run the virtual hook of the group, look up the
// handle stored under a name in the scene com object and hand the object behind it to 0x0053FD20.
//
//   uint32_t __thiscall CMapGroup_Load2(void* this);     // plain RET, no stack argument; EAX = the result of 0x0053FD20 (all of EAX)
//
//   this->vf27();                                        // call [vt+0x6C], slot 0x6C / 4 = 27 of the stored vtable 0x0065B4E0 (target 0x00543230: plain RET, no stack argument); result dead (EAX is overwritten by the next call)
//   com = 0x00422270([g_pSysInterface]->0x98);           // GetSceneCom: __thiscall, no stack argument, `lea eax,[ecx+0x1C4B]`
//   L = 0;                                               // a 4-byte local (the frame holds only the `push ecx`)
//   com->vf34(0x0068DF98, &L);                           // call [vt+0x88] of a loaded pointer: two stack arguments (name, address of the local); the result is dead
//   h = 0x0040D7D0(L);                                   // __thiscall (ECX = L), plain RET; writes all of EAX on every path (xor eax,eax / mov eax,[..])
//   return 0x0053FD20(h);                                // __thiscall (ECX = h), plain RET; its first instructions load EAX, so the entry EAX never reaches its ret
//
// Global: g_pSysInterface 0x006A8C64 (pointer, read once, unchecked). Address-of: 0x0068DF98 (immediate).
// Verified in the function lab (tests/lab/CMapGroup_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMapGroup_Load2(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 27);
    void* const com = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t local = 0;
    h2::vcall<uint32_t>(com, 34, reinterpret_cast<uint32_t>(h2::gaddr(0x0068DF98)), reinterpret_cast<uint32_t>(&local));
    const uint32_t h = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(local));
    return h2::callThis<uint32_t>(0x0053FD20, reinterpret_cast<const void*>(h));
}

} // namespace h2::impl
