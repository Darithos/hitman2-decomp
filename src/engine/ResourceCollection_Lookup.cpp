// ResourceCollection_Lookup -- 0x0042A870 -- locale.cpp: look a '/'-separated path up in a packed, case-insensitively sorted name table; returns a pointer just after the matching entry's
// name terminator, or 0.
//
//   uint32_t __stdcall-like(const char* path, const uint8_t* table);   // RET 8; ECX and EDX are not read (EDX is loaded from the first stack argument), so it is a free function,
//                                                                      // declared __fastcall(ecx, edx, path, table) here (rule (n): a naked / stack-RET function is never __stdcall)
//   table: byte count; then dwords at table + 4*i - 3 (i = 1 .. count-1) = string offsets relative to base = table + 4*count - 3 (entry 0 has offset 0);
//          the strings are NUL terminated; each entry's name is followed directly by the sub-table of that entry (same format).
//   loop: skip leading '/' of path; n = length of the next component (up to '/' or NUL);
//         binary search (lo, remaining; mid = lo + remaining/2) with 0x006191A0(base + offset(mid), path, n) (__cdecl, 3 arguments, `add esp,0xc`; a case-insensitive strncmp: < 0 -> go right);
//         if lo >= count or the compare at lo != 0 -> return 0;
//         s = base + offset(lo); if path[n] == 0: return s[n] == 0 ? s + n + 1 : 0;   (EAX is fully written: `(bl != 0 ? 0 : -1) & edx`)
//         else table = s + n + 1; path += n + 1; repeat.
//   (the original also stores into its own argument slots (`mov [esp+0x24],edx`, `mov [esp+0x20],edx`): writes own arg slot; callee pops, harmless.)
// pad: none. Free function (no `this`): the PS2 twin has a this pointer, the PC code never reads ECX. No direct caller was checked in the lab dump.
// Verified in the function lab (tests/lab/ResourceCollection_Lookup.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ResourceCollection_Lookup(void* /*ecx*/, void* /*edx*/, const uint8_t* path, const uint8_t* table) {
    for (;;) {
        while (*path == '/') ++path;                                         // skip leading separators
        uint32_t n = 0;
        while (path[n] != 0 && path[n] != '/') ++n;                          // length of this component

        const uint32_t count = table[0];
        const uint8_t* const base = table + count * 4 - 3;
        uint32_t lo = 0;
        int32_t remaining = static_cast<int32_t>(count);
        while (remaining > 0) {                                              // binary search for the first entry that is not < the component
            const int32_t half = remaining >> 1;
            const uint32_t mid = lo + static_cast<uint32_t>(half);
            const uint32_t offset = mid != 0 ? h2::rd<uint32_t>(table, mid * 4 - 3) : 0u;
            const int32_t r = h2::callCdecl<int32_t>(0x006191A0, static_cast<const void*>(base + offset), static_cast<const void*>(path), n);
            if (r < 0) {
                lo = mid + 1;
                remaining = remaining - half - 1;
            } else {
                remaining = half;
            }
        }
        const uint32_t offset = lo != 0 ? h2::rd<uint32_t>(table, lo * 4 - 3) : 0u;
        const uint8_t* const s = base + offset;
        if (static_cast<int32_t>(lo) >= static_cast<int32_t>(count)) return 0u;
        if (h2::callCdecl<int32_t>(0x006191A0, static_cast<const void*>(s), static_cast<const void*>(path), n) != 0) return 0u;
        const uint8_t* const next = s + n + 1;
        if (path[n] == 0) return s[n] == 0 ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(next)) : 0u;
        table = next;
        path = path + n + 1;
    }
}

} // namespace h2::impl
