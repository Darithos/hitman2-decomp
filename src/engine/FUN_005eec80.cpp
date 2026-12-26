// FUN_005eec80 -- 0x005EEC80 -- sound.cpp (virtual method, address stored in the vtables 0x00661478 / 0x00661868): find, among the entries of the sound engine's table, the record whose
// two ids equal (a1, a2) in EITHER order, and return its value at +8; 0 when an argument is 0, the table is missing, empty or nothing matches.
//
//   uint32_t __thiscall FUN_005eec80(void* this, uint32_t a1, uint32_t a2);    // RET 8; ECX = this is read first (`mov esi,[ecx+0x4a04]`)
//
//   if (a1 == 0 || a2 == 0) return 0;
//   base = [this+0x4A04]; if (!base) return 0;            // base = the engine's data block
//   hdr  = base + [base];  count = (int)[hdr+0x10];       // signed: `jle` / `jl`
//   list = base + [hdr+0x28];                              // array of dword offsets of records, relative to base
//   for (i = 0; i < count; ++i, list += 4) {
//       rec = base + [list]; id1 = [rec+0xC]; id2 = [rec+0x10];
//       if ((a1 == id1 && a2 == id2) || (a1 == id2 && a2 == id1)) return [rec+8];
//   }
//   return 0;                                              // EAX = 0 on every no-match exit (written by `xor eax,eax` / `mov eax,[esp+0x10]` = 0)
//
// Full EAX is written on every path (0 or a loaded dword): no entryEax. No calls, no globals. Verified in the function lab (tests/lab/FUN_005eec80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eec80(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (a1 == 0u) return 0u;
    if (a2 == 0u) return 0u;
    uint8_t* const base = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x4A04)));
    if (base == nullptr) return 0u;
    uint8_t* const hdr = base + h2::rd<uint32_t>(base, 0);
    const int32_t count = static_cast<int32_t>(h2::rd<uint32_t>(hdr, 0x10));
    uint8_t* list = base + h2::rd<uint32_t>(hdr, 0x28);
    for (int32_t i = 0; i < count; ++i, list += 4) {
        const uint32_t off = h2::rd<uint32_t>(list, 0);
        const uint32_t id1 = h2::rd<uint32_t>(base, off + 0xC);
        uint8_t* const rec = base + off;
        if (a1 == id1 && a2 == h2::rd<uint32_t>(rec, 0x10)) return h2::rd<uint32_t>(rec, 8);
        if (a1 == h2::rd<uint32_t>(rec, 0x10) && a2 == id1) return h2::rd<uint32_t>(rec, 8);
    }
    return 0u;
}

} // namespace h2::impl
