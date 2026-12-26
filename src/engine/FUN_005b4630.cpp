// FUN_005b4630 -- 0x005B4630 -- look a record up by name in the table at this+4 (0x005B44A0) and, when found, copy it out: 26 bytes of the record to `dest` and its dword at +0x1A to *extra.
//
//   uint32_t __thiscall FUN_005b4630(void* this, const char* name, void* dest, uint32_t* extra);   // RET 0xC; vtable slot of the class block at 0x0065F3C8 (no direct caller)
//
//   rec = 0x005B44A0(this + 4, name);                   // __thiscall, one stack argument (RET 4); returns the record pointer or 0 (its single `ret` follows `mov eax,esi`: writes all of EAX)
//   if (rec == 0) return 0;                             // `xor al,al` with EAX already 0 (the `test eax,eax` just proved it): EAX = 0
//   v = *(uint32_t*)(rec + 0x1A);                       // read first ...
//   *extra = v;                                         // ... stored before the copy
//   copy 26 bytes rec[0..26) -> dest                    // `mov ecx,6 ; rep movsd ; movsw`: six dwords forward, then one word
//   return (rec & 0xFFFFFF00) | 1;                      // `mov al,1`: only AL is written, EAX = the record pointer with its low byte replaced
//
// EAX AT THE RET: 0 on failure; on success only AL is written, so EAX = (rec & ~0xFF) | 1 (callers test AL). Declared uint32_t and returned in full.
// Callee 0x005B44A0 is not "leaky": its only `ret` follows `mov eax,esi`, so no preload of EAX is needed.
// Verified in the function lab (tests/lab/FUN_005b4630.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b4630(void* self, void* /*edx*/, const void* name, void* dest, void* extra) {
    const void* const rec = h2::callThis<const void*>(0x005B44A0, static_cast<uint8_t*>(self) + 4, name);
    if (rec == nullptr) return 0u;
    const uint32_t v = h2::rd<uint32_t>(rec, 0x1A);
    h2::wr<uint32_t>(extra, 0, v);
    // rep movsd (6 dwords, forward) then movsw: copied element by element so an overlapping source/destination behaves like the original
    for (unsigned i = 0; i < 6; ++i) h2::wr<uint32_t>(dest, 4 * i, h2::rd<uint32_t>(rec, 4 * i));
    h2::wr<uint16_t>(dest, 24, h2::rd<uint16_t>(rec, 24));
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
