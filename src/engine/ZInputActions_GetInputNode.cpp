// ZInputActions_GetInputNode -- 0x00409190 -- actions.cpp: look an input node name up in the static node table at 0x006820C0 and return its global index.
//
//   uint32_t __stdcall ZInputActions_GetInputNode(const char* name);   // RET 4, ECX never read (stdcall form, __fastcall(ecx, edx, name)); EAX = group base + index in the group, or 0xFFFFFFFF
//
//   Table (static .data, 16-byte group records at 0x006820C0 + 0x10*k): [+0] group base index, [+8] (= address 0x006820C8 + 0x10*k) pointer to the group's 12-byte item records {name*, ?, ?}, the
//   list of items ends at a record whose name pointer is 0, the list of groups ends at a group whose [+8] pointer is 0.
//
//   if ([0x006820C8] == 0) return -1;                       // first read: the test; then the same dword is read AGAIN as the first group's item pointer (`mov eax,0x6820C8 ; mov eax,[eax]`)
//   for (k = 0;; ) {
//       p = [0x006820C8 + 0x10*k];
//       if ([p] != 0)                                         // an empty first name skips the group
//           for (i = 0, s = p;; ) {
//               if (cmp([s], name) == 0) return [0x006820C0 + 0x10*k] + i;       // 0x00619070: __cdecl, two arguments (RET, caller add esp,8), arguments pushed (name, [s]) -> C order ([s], name)
//               n = [s+0xC];  s += 0xC;  ++i;  if (n == 0) break;
//           }
//       n = [0x006820C8 + 0x10*(k+1)];  ++k;  if (n == 0) return -1;
//   }
//
// Globals (tools/lab_globals_task.md): 0x006820C8 (a pointer-like dword, read twice) and the table at 0x006820C0 (INDEXED: [0x006820C0 + 16*k]), all read-only; declared as one region in the test.
// Verified in the function lab (tests/lab/ZInputActions_GetInputNode.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZInputActions_GetInputNode(void* /*ecx*/, void* /*edx*/, const char* name) {
    if (h2::g<uint32_t>(0x006820C8) == 0u) return 0xFFFFFFFFu;
    uint32_t ebx = 0x006820C8u;                  // address of the current group's [+8] pointer
    uint32_t ebp = 0u;                           // group number
    uint32_t p = h2::g<uint32_t>(ebx);
    for (;;) {
        uint32_t edi = 0u;
        if (h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0) != 0u) {
            uint32_t s = p;
            for (;;) {
                const uint32_t nm = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(s)), 0);
                if (h2::callCdecl<uint32_t>(0x00619070, reinterpret_cast<const char*>(static_cast<uintptr_t>(nm)), name) == 0u)
                    return h2::g<uint32_t>(0x006820C0u + (ebp << 4)) + edi;
                const uint32_t n = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(s)), 0xC);
                s += 0xCu;
                ++edi;
                if (n == 0u) break;
            }
        }
        const uint32_t nx = h2::g<uint32_t>(ebx + 0x10u);
        ebx += 0x10u;
        ++ebp;
        if (nx == 0u) return 0xFFFFFFFFu;
        p = h2::g<uint32_t>(ebx);
    }
}

} // namespace h2::impl
