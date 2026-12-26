// FUN_005b7580 -- 0x005B7580 -- iozip.cpp: finds the directory entry whose name equals a1 in the packed entry table of a zip archive object.
//   buf = a1 with every '/' replaced by '\\' (the copy includes the terminating NUL; a local 0x200-byte buffer, the original's `sub esp,0x200`);
//   hdr = [this+0x11];  flags = [hdr+4];  if (flags >= 0 (bit 31 clear) || [hdr+0xC] == 0) return 0;      // the sign test is on the whole dword: `test ecx,ecx ; jns`
//   e = (flags & 0x40000000) ? hdr + [hdr+0x10]*4 + 0x14 : hdr + 0x10;      // first entry
//   for (n = [hdr+0xC]; n != 0; --n) {
//        f = [e+4] & 0xC0000000;   name = (f == 0x40000000 || f == 0x80000000 || f == 0xC0000000) ? e + [e+8] : e + 8;
//        if (0x00619070(buf, name) == 0) return e;                // cdecl, 2 args, `add esp,8`: 0 = equal
//        e += [e+4] & 0x3FFFFFFF }
//   return 0
//
//   uint32_t __thiscall FUN_005b7580(void* this, const char* a1);   // RET 4
//   EAX: e or 0, full writes. Packed field [this+0x11] (a pointer to the archive's directory header).
//   cov_waiver +0x73 (`xor esi,esi` at 0x005B75F3): unreachable, its only jump is `jns` at 0x005B75DB which tests the same ECX that the earlier `jns 0x005B763B` at 0x005B75D0 already sent away when non-negative.
//   Not reproduced: the dead sign branch (above); pad 0x005B75AD(3 bytes `lea ecx,[ecx]`, skipped in C++). The compare callee 0x00619070 is called through h2::callCdecl (EDX not live).
// Verified in the function lab (tests/lab/FUN_005b7580.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7580(void* self, void* /*edx*/, const char* a1) {
    char buf[0x200];
    uint32_t len = 0;
    while (a1[len] != 0) ++len;
    const uint32_t n = len + 1;
    for (uint32_t i = 0; i != n; ++i) buf[i] = (a1[i] == '/') ? '\\' : a1[i];
    void* const hdr = h2::rdp(self, 0x11);
    const uint32_t flags = h2::rd<uint32_t>(hdr, 4);
    if (static_cast<int32_t>(flags) >= 0) return 0u;
    uint32_t count = h2::rd<uint32_t>(hdr, 0xC);
    if (count == 0) return 0u;
    uint32_t e = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(hdr));
    if (flags & 0x40000000u) e += h2::rd<uint32_t>(hdr, 0x10) * 4 + 0x14; else e += 0x10;
    do {
        const void* const ep = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
        const uint32_t f = h2::rd<uint32_t>(ep, 4) & 0xC0000000u;
        uint32_t name;
        if (f == 0x40000000u || f == 0x80000000u || f == 0xC0000000u) name = h2::rd<uint32_t>(ep, 8) + e; else name = e + 8;
        if (h2::callCdecl<uint32_t>(0x00619070, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)), name) == 0) return e;
        e += h2::rd<uint32_t>(ep, 4) & 0x3FFFFFFFu;
    } while (--count != 0);
    return 0u;
}

} // namespace h2::impl
