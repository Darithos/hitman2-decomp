// FUN_00531270 -- 0x00531270 -- (sysmemnew.h) look a value up in the 16-byte-entry table at [g_pSysInterface + 0x1708]: find the first entry whose range [base, base + len) (signed) contains the
// argument and return (entryIndex << 16) - base + value; -1 when the table pointer is null (or the walk wraps the address space to 0).
// Caller: FUN_00533080 0x005330FF (`mov ecx,edi ; call`, the result is used as `mov ebp,eax ; shr ecx,16`).
//
//   uint32_t __fastcall FUN_00531270(int32_t value /*ECX*/);     // plain RET, no stack argument; ECX = the value, read before it is written; EAX = result in full (every path writes all of EAX)
//
//   t = *(Entry**)([g_pSysInterface] + 0x1708);               // g_pSysInterface (0x006A8C64) read once, unchecked; t may be null
//   for (i = 0; t != 0; ) {                                   // `xor eax,eax ; test edx,edx ; jz -1`
//       base = t[0];                                          // dword at +0, signed compare `jg` / `cmp`
//       if (!(base > value)) { end = t[3] + base; if (end > value) return (i << 16) - base + value; }     // dword at +0xC = the length
//       ++i; t += 16 bytes; if (t == 0) break;                // `add edx,0x10 ; jnz`: only a wrap to address 0 ends the loop
//   }
//   return -1;                                                // `or eax,-1`
//
// Verified in the function lab (tests/lab/FUN_00531270.cpp). The wrap-to-0 exit cannot be driven (it needs a table at the end of the address space); the null-table exit shares the -1 return.
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00531270(int32_t value, void* /*edx*/) {
    uint8_t* t = static_cast<uint8_t*>(h2::rdp(h2::gp(0x006A8C64), 0x1708));
    uint32_t i = 0;
    if (t == nullptr) return 0xFFFFFFFFu;
    do {
        const int32_t base = h2::rd<int32_t>(t, 0);
        if (!(base > value)) {
            const int32_t end = static_cast<int32_t>(static_cast<uint32_t>(h2::rd<int32_t>(t, 0xC)) + static_cast<uint32_t>(base));
            if (end > value) return (i << 16) - static_cast<uint32_t>(h2::rd<int32_t>(t, 0)) + static_cast<uint32_t>(value);
        }
        ++i;
        t += 0x10;
    } while (t != nullptr);
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
