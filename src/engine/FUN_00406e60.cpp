// FUN_00406e60 -- 0x00406E60 -- configreader.cpp: look a name up in the group/item table that hangs off the system interface (object at [g_pSysInterface+0x1708]) and return its global index.
//
//   uint32_t __stdcall FUN_00406e60(const char* name);   // RET 4, ECX never read (stdcall form, __fastcall(ecx, edx, name)); EAX = group base + index in the group, or 0xFFFFFFFF
//
//   O = [g_pSysInterface + 0x1708];                         // g_pSysInterface 0x006A8C64: pointer global read once, unchecked
//   Table in O: 16-byte group records at O + 0x10*k: [+0] group base index, [+8] pointer to the group's 12-byte item records {name*, ?, ?}; items end at a record with name 0; groups end at a group whose [+8] is 0.
//   if ([O+8] == 0) return -1;
//   for (k = 0;; ) {
//       p = [O + 8 + 0x10*k];
//       if ([p] != 0)
//           for (i = 0, s = p;; ) {
//               if (cmp([s], name) == 0) return [O + 0x10*k] + i;        // 0x00619070: __cdecl, two arguments (RET, caller add esp,8), arguments pushed (name, [s]) -> C order ([s], name)
//               n = [s+0xC];  s += 0xC;  ++i;  if (n == 0) break;
//           }
//       n = [O + 8 + 0x10*(k+1)];  ++k;  if (n == 0) return -1;
//   }
//
// Same loop as ZInputActions_GetInputNode (0x00409190) over a table inside an object instead of the static table. O is kept in a stack slot across the calls (not re-read).
// Global: g_pSysInterface 0x006A8C64 (pointer, read once). pad 0x00406E8E (2 bytes, `mov edi,edi`, loop alignment): skipped.
// Verified in the function lab (tests/lab/FUN_00406e60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00406e60(void* /*ecx*/, void* /*edx*/, const char* name) {
    void* const sys = h2::gp(0x006A8C64);
    void* const O = h2::rdp(sys, 0x1708);
    uint32_t ebp = 0u;
    uint32_t ebx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(O)) + 8u;     // address of the current group's [+8] pointer
    if (h2::rd<uint32_t>(O, 8) == 0u) return 0xFFFFFFFFu;
    uint32_t p = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ebx)), 0);
    for (;;) {
        uint32_t edi = 0u;
        if (h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0) != 0u) {
            uint32_t s = p;
            for (;;) {
                const uint32_t nm = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(s)), 0);
                if (h2::callCdecl<uint32_t>(0x00619070, reinterpret_cast<const char*>(static_cast<uintptr_t>(nm)), name) == 0u)
                    return h2::rd<uint32_t>(O, ebp << 4) + edi;
                const uint32_t n = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(s)), 0xC);
                s += 0xCu;
                ++edi;
                if (n == 0u) break;
            }
        }
        const uint32_t nx = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ebx)), 0x10);
        ebx += 0x10u;
        ++ebp;
        if (nx == 0u) return 0xFFFFFFFFu;
        p = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ebx)), 0);
    }
}

} // namespace h2::impl
