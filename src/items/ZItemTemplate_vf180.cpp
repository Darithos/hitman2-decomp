// ZItemTemplate vtable slot 180 -- 0x00472DB0 -- build a NEW list object holding the distinct values of the list at this+0x70 (each value once, tracked in a 32-bit mask by `1 << value`), and return it.
//
//   uint32_t __thiscall ZItemTemplate_vf180(ZItemTemplate* this);      // plain RET, no stack args; EAX = the new list object (0 when the allocation failed)
//
//   S = <local string object A: 0x005B2900 (ctor: `[A] = A+4; [A+4] = 0`) ... 0x005B28D0 (dtor) at the end>      // never used in between (its only effect: allocator traffic of the dtor)
//   p = cdecl 0x004DFA10(0x1C);  newList = p ? thiscall 0x005ADE50(p, 0x20, 0) : 0;                            // RET 8; its result (EAX = ECX) is kept in EBP; the arguments are (0x20, 0)
//   mask = 0;
//   L = [this+0x70];
//   if (L != 0) {
//       L.vf18(&it);                                                                                      // vtable +0x48, 1 stack arg (RET 4); it = 12 bytes (the original's frame slot)
//       r = [this+0x70].vf20(&it);                                                                        // vtable +0x50, 1 stack arg; [this+0x70] RE-READ; the result is the element value
//       while (it[0] != 0) {                                                                              // the FIRST DWORD OF THE ITERATOR is tested, not the result
//           bit = 1 << (r & 31);                                                                          // `shl edx,cl` (hardware masks the count to 5 bits)
//           if ((mask & bit) == 0) { mask |= bit; newList.vf1(r); }                                       // vtable +0x04 of the new list, 1 stack arg; the allocation-failure case would fault here
//           r = [this+0x70].vf20(&it);                                                                    // [this+0x70] RE-READ
//       }
//   }
//   0x005B28D0(ecx = A);
//   return newList;
//
// EAX AT THE RET: `mov eax,ebp` = the new list object (the 0x005ADE50 result, or 0): a plain uint32_t pointer; callee results of the slot-18/20/1 calls do not reach EAX. The slot-20 result is consumed whole
// (statically no slot-20 target leaves EAX untouched: tools/audit_callee_eax.py `leaky` False), so no preload thunk. The lab's 0x005ADE50 mock returns its ECX like the real function (`EAX = ECX`).
// LOCALS (R2): the string A occupies the rest of the original's 0x90-byte frame: 0x80 bytes (esp+0x1C up to the saved SEH link) -- a 0x80-byte buffer here, the lab mocks of 0x005B2900/0x005B28D0 write all of it;
// `it` is the 12 bytes below the temp slot (esp+0xC): 12 bytes here. THE MSVC 6 EXCEPTION FRAME (push -1 / handler 0x0062DC49 / fs:[0], state byte 0/1/-1) IS NOT REPRODUCED: if an exception is raised inside one of
// the callees the original's handler would destroy A (0x005B28D0) while unwinding; we do not (unchecked by the lab; no observable difference on normal paths). Page 0 cannot be mapped in the lab: the path where the
// allocation fails AND the list yields elements (a null dereference in the original) is not driven.
// Verified in the function lab (tests/lab/ZItemTemplate_vf180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline void* PW(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZItemTemplate_vf180(void* self, void* /*edx*/) {
    alignas(16) uint8_t strA[0x80];                             // the original's local string object (room: 0x80 bytes of the 0x90 frame)
    uint32_t it[3];                                             // the original's 12-byte iterator
    h2::callThis<uint32_t>(0x005B2900, strA);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    uint32_t newList = 0u;                                      // EBP
    if (p != 0u) newList = h2::callThis<uint32_t>(0x005ADE50, P(p), 0x20u, 0u);
    uint32_t mask = 0u;                                         // ESI
    void* const l = h2::rdp(self, 0x70);
    if (l != nullptr) {
        h2::vcall<uint32_t>(l, 18, static_cast<void*>(it));
        uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x70), 20, static_cast<void*>(it));
        while (it[0] != 0u) {
            const uint32_t bit = 1u << (r & 31u);
            if ((mask & bit) == 0u) {
                mask |= bit;
                h2::vcall<uint32_t>(PW(newList), 1, r);
            }
            r = h2::vcall<uint32_t>(h2::rdp(self, 0x70), 20, static_cast<void*>(it));
        }
    }
    h2::callThis<uint32_t>(0x005B28D0, strA);
    return newList;
}

} // namespace h2::impl
