// ZPATHGROUP vtable slot 170 -- 0x0044B170 -- debug draw of a path group that has exactly one child: walk the child list through the iterator method (vf21), count the children that are
// not the list head, and when there is exactly one, draw the child's name as a debug label in 3D (vf139) at the child's world transform.
//
//   uint32_t __thiscall ZPATHGROUP_vf170(ZPATHGROUP* this);        // plain RET; EAX = see below
//
// ZPATHGROUP has no derived class (data/vtables_raw.json), so its vtable is always 0x00644950: slot 21 = 0x00441540 (iterator step), slot 113 = 0x0043C550 (returns its out pointer),
// slot 139 = 0x004412F0 (xor eax,eax / ret 0x14). The frame is `sub esp,0xD8`: L+0x00 iterator, +0x04 vec3 B, +0x10 vec3 A, +0x1C vec3 C, +0x28 vec3 position, +0x34 3x3 matrix (0x24 bytes),
// +0x58 the 0x80-byte ZString up to the saved fs:[0]; one 0xD8-byte array with exactly these offsets is used so every callee has the original's room (R2).
//
//   it = [this+8]; count = 0; first = true; eax = fs:[0] (entry value);
//   if (it != 0) {
//     do {                                                  // phase 1: count the children
//       if (it != [this+8]) {                               // [this+8] is RE-READ every round
//         ++count;
//         vec = first ? &A : &B;  vec = (0,0,0);  callThis(0x005BD700, it, vec);   // transforms the (zeroed) vector by the child's chain: its world position; A = B afterwards (dead)
//         first = false;
//       }
//       eax = vcall slot21(this, &it);                      // __thiscall, ONE stack arg (RET 4): advances `it`, 0 at the end
//     } while (it != 0);
//     if (count == 1) {                                     // phase 2: find that child again
//       it = [this+8];
//       if (it != 0) {
//         while (it == [this+8]) { eax = vcall slot21(this, &it); if (it == 0) return eax; }   // skip the head
//         callThis(0x005BD0E0, it, &matrix, &pos);          // __thiscall, TWO stack args (RET 8): (matrix, position)
//         C = (100.0f, 0.0f, 100.0f);
//         zs = vcall slot113(this, &str, 0);                // __thiscall, TWO stack args (RET 8): builds the name string in the local; returns its pointer
//         vt = [this];                                      // vtable re-read here (before the next calls), as the original does
//         s = callThis(0x005B3060, zs);                     // `mov eax,[ecx]; ret`: the char* of the string
//         call vt[139](this, &matrix, &pos, &C, 0x00C08080, s);   // __thiscall, FIVE stack args (RET 0x14); result dead
//         return callThis(0x005B28D0, &str);                // ZString::~ZString(): its result is the function's EAX
//       }
//     }
//   }
//   return eax;
//
// EAX AT THE RET: (a) list empty: the value of fs:[0] at entry (the original has loaded it into EAX for its exception frame and nothing overwrites it) = the caller's SEH chain head, a stack
// address that is junk for any caller; it is reproduced with __readfsdword(0) (this function installs no exception frame). (b) otherwise the result of the last slot-21 call: 0x00441540 writes
// EAX on all its paths, so a plain virtual call is exact. (c) body path: the result of the ZString destructor 0x005B28D0 (writes EAX on its first instruction, so no entry-EAX preload is needed;
// for an inline string its result is the address of the stack local = stack junk, not bit-reproducible, the call is reproduced). Slot 21 mock results and the other callee results are scripted
// in the lab. The dead stores A = B and the MSVC 6 exception frame (push -1 / handler / fs:[0]) are not observable. Verified in the function lab (tests/lab/ZPATHGROUP_vf170.cpp).
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall ZPATHGROUP_vf170(void* self, void* /*edx*/) {
    uint8_t L[0xD8];                                        // the original's `sub esp,0xD8` frame (see the layout above)
    uint8_t* const itp = L;
    uint32_t eax = static_cast<uint32_t>(__readfsdword(0));
    uint32_t it = rd<uint32_t>(self, 0x08);
    wr<uint32_t>(itp, 0, it);
    if (it == 0u) return eax;
    uint32_t count = 0;
    bool first = true;
    for (;;) {
        it = rd<uint32_t>(itp, 0);
        if (it != rd<uint32_t>(self, 0x08)) {
            ++count;
            if (first) {
                wr<uint32_t>(L, 0x10, 0u); wr<uint32_t>(L, 0x14, 0u); wr<uint32_t>(L, 0x18, 0u);
                h2::callThis<uint32_t>(0x005BD700, P(it), A(L + 0x10));
                first = false;
            } else {
                wr<uint32_t>(L, 0x04, 0u); wr<uint32_t>(L, 0x08, 0u); wr<uint32_t>(L, 0x0C, 0u);
                h2::callThis<uint32_t>(0x005BD700, P(it), A(L + 0x04));
                wr<uint32_t>(L, 0x10, rd<uint32_t>(L, 0x04));
                wr<uint32_t>(L, 0x14, rd<uint32_t>(L, 0x08));
                wr<uint32_t>(L, 0x18, rd<uint32_t>(L, 0x0C));
            }
        }
        eax = h2::vcall<uint32_t>(self, 21, A(itp));
        if (rd<uint32_t>(itp, 0) == 0u) break;
    }
    if (count != 1u) return eax;
    it = rd<uint32_t>(self, 0x08);
    wr<uint32_t>(itp, 0, it);
    if (it == 0u) return eax;
    for (;;) {
        it = rd<uint32_t>(itp, 0);
        if (it != rd<uint32_t>(self, 0x08)) break;
        eax = h2::vcall<uint32_t>(self, 21, A(itp));
        if (rd<uint32_t>(itp, 0) == 0u) return eax;
    }
    h2::callThis<uint32_t>(0x005BD0E0, P(it), A(L + 0x34), A(L + 0x28));
    wr<uint32_t>(L, 0x1C, 0x42C80000u);
    wr<uint32_t>(L, 0x20, 0u);
    wr<uint32_t>(L, 0x24, 0x42C80000u);
    const uint32_t zs = h2::vcall<uint32_t>(self, 113, A(L + 0x58), 0u);
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, P(zs));
    typedef uint32_t(__thiscall * Vf139)(const void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    reinterpret_cast<Vf139>(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0x22C)))(self, A(L + 0x34), A(L + 0x28), A(L + 0x1C), 0x00C08080u, s);
    return h2::callThis<uint32_t>(0x005B28D0, L + 0x58);
}

} // namespace h2::impl
