// ZHitmanActionReloadItem_GetReloadAnim -- 0x005258C0 -- ZHitmanActionReloadItem::GetReloadAnim(ZItemTemplateWeapon*) (vtable slot at 0x00659348, no direct caller): look the weapon template's name
// (a0[+4], "<NONAME>" at 0x00684A94 when null) up in the 24-entry table at the pointer stored in 0x006AFD7C with bsearch (0x005A277A, comparator 0x00525670, entry size 0x30) and copy the found
// 0x30-byte entry into this+0x2C, after clearing this+0x2C .. this+0x5C (0x30 bytes by `rep stosd` plus one byte at this+0x5C by `stosb`).
//
//   uint32_t __thiscall ZHitmanActionReloadItem_GetReloadAnim(void* this, void* a0);   // RET 4; EAX = the dword loaded from this+0x5D BEFORE the copy (the original's last `mov eax,[ebp+0x5D]`, dead data left in EAX)
//
//   key = a0[+4];  if (key == 0) key = 0x00684A94;                  // the original stores it in its own argument slot and passes the ADDRESS of that slot as the key
//   memset(this+0x2C, 0, 0x30);  this[+0x5C] (byte) = 0;            // rep stosd (12 dwords) + stosb
//   e = 0x005A277A(&key, [0x006AFD7C], 0x18, 0x30, 0x00525670);     // bsearch, __cdecl (`add esp,0x14`), 5 arguments; returns a pointer to the found entry (null would crash the original's copy)
//   eax = this[+0x5D] (dword, unaligned);
//   memcpy(this+0x2C, e, 0x30);                                     // rep movsd (12 dwords, forward)
//   return eax;
//
// The PS2 twin returns *(this+0x60); the PC asm loads the dword at this+0x5D (the byte at this+0x5C is cleared first, the load happens before the copy): the asm wins, the lab compares it.
// Globals: 0x006AFD7C (a table pointer read as a value, 4 bytes, read once).
// Verified in the function lab (tests/lab/ZHitmanActionReloadItem_GetReloadAnim.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHitmanActionReloadItem_GetReloadAnim(void* self, void* /*edx*/, void* a0) {
    uint32_t key = h2::rd<uint32_t>(a0, 4);
    if (key == 0) key = 0x00684A94u;
    uint8_t* const dst = static_cast<uint8_t*>(self) + 0x2C;
    for (unsigned i = 0; i < 12; ++i) h2::wr<uint32_t>(dst, i * 4, 0u);                  // rep stosd
    h2::wr<uint8_t>(dst, 0x30, 0);                                                          // stosb
    const uint32_t base = h2::g<uint32_t>(0x006AFD7C);
    const uint32_t found = h2::callCdecl<uint32_t>(0x005A277A, &key, base, 0x18u, 0x30u, 0x00525670u);
    const uint32_t e = h2::rd<uint32_t>(self, 0x5D);
    const uint8_t* const src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(found));
    for (unsigned i = 0; i < 12; ++i) h2::wr<uint32_t>(dst, i * 4, h2::rd<uint32_t>(src, i * 4));   // rep movsd
    return e;
}

} // namespace h2::impl
