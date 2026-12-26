// ZGROUP vtable slot 160 -- 0x004415B0 -- advance a tree-walk cursor to the next object whose flag 0x100000 is set (0 = end).
//
//   uint32_t __thiscall ZGROUP_vf160(ZGROUP* this, void** cursor);           // RET 4; *cursor is read and updated; RETURNS EAX (callers use it): see below
//
// EAX AT THE RET: the last value the original loaded into EAX on each exit --
//   cursor reached the stop marker (this->+0x08): the marker value itself (the compared value, == this->+0x08);   Y accepted in step 2: Y;
//   N accepted in step 3: flags(N) (the dword that was tested, bit 0x100000 set);   the sibling link was 0: 0.

// flags(T) = (T->+0x54 == 0) ? 0x200002 : *(uint32*)( (*(T->+0x54)->+0x0C) + 0x23 )   (an unaligned dword inside a sub-object)
// 1. If this->+0x4C == 0 and *cursor == this->+0x08: *cursor = 0, done.
// 2. Y = *(*cursor->+0x54 + 0x50) (no null test on the first link): if Y != 0 and flags(Y) & 0x100000: *cursor = Y, done.
// 3. Loop: N = *cursor->+0x60; if N != 0: *cursor = N and, if flags(N) & 0x100000, done. Then *cursor = *cursor->+0x50 (the next sibling);
//    if it equals this->+0x08: *cursor = 0, done; if it is 0: done (cursor 0); otherwise repeat.
//
// Verified in the function lab (tests/lab/ZGROUP_vf160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static uint32_t zgroup160_flags(const void* obj) {
    const void* z = rdp(obj, 0x54);
    if (!z) return 0x200002;
    return rd<uint32_t>(rdp(z, 0x0C), 0x23);
}

uint32_t __fastcall ZGROUP_vf160(void* self, void* /*edx*/, void* cursorPtr) {
    const uint32_t sentinel = rd<uint32_t>(self, 0x08);
    if (rd<uint32_t>(self, 0x4C) == 0 && rd<uint32_t>(cursorPtr, 0) == sentinel) {
        wr<uint32_t>(cursorPtr, 0, 0);
        return sentinel;                                                   // EAX = *cursor, which was equal to the marker
    }
    {
        const void* y = rdp(rdp(rdp(cursorPtr, 0), 0x54), 0x50);
        if (y && (zgroup160_flags(y) & 0x100000)) {
            wr<uint32_t>(cursorPtr, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(y)));
            return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(y));  // EAX = Y
        }
    }
    for (;;) {
        void* n = rdp(rdp(cursorPtr, 0), 0x60);
        if (n) {
            wr<uint32_t>(cursorPtr, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n)));
            const uint32_t nf = zgroup160_flags(n);
            if (nf & 0x100000) return nf;                                  // EAX = flags(N), the tested dword
        }
        const uint32_t next = rd<uint32_t>(rdp(cursorPtr, 0), 0x50);
        wr<uint32_t>(cursorPtr, 0, next);
        if (next == rd<uint32_t>(self, 0x08)) {
            wr<uint32_t>(cursorPtr, 0, 0);
            return next;                                                   // EAX = next, which was equal to the marker
        }
        if (next == 0) return 0;                                           // EAX = next = 0
    }
}

} // namespace h2::impl
