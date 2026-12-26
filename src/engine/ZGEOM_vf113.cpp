// ZGEOM vtable slot 113 -- 0x0043C550 -- return a copy of the geometry's name: let this.vf112 fill a temporary string, copy-construct the caller's string from it, destroy the temporary.
//
//   MYSTR* __thiscall ZGEOM_vf113(ZGEOM* this, MYSTR* out, uint32_t flag);          // RET 8; EAX = out (the first stack argument)
//
//   ZString tmp;                                              // 0x80-byte local after a 4-byte slot (`sub esp,0x84`; the slot only holds the compiler's cleanup flag)
//   callThis(0x005B2900, &tmp);                               // ZString::ZString() (RET 0)
//   this.vf112(&tmp, flag);                                   // slot +0x1C0, __thiscall, two stack args (RET 8); result dead
//   callThis(0x005B2A60, out, &tmp);                          // ZString::ZString(const ZString&) on the caller's storage (RET 4)
//   callThis(0x005B28D0, &tmp);                               // ~ZString
//   return out;
//
// EAX AT THE RET: `out` (ESI, the first stack argument; `mov eax,esi` after the destructor) -- not the destructor's result. Callee-EAX: the slot-112 result is dead; all callees write EAX
// fully anyway. R2: the string local has the original's 0x80 bytes (frame = 4 + 0x80). The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// No globals. Verified in the function lab (tests/lab/ZGEOM_vf113.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGEOM_vf113(void* self, void* /*edx*/, void* out, uint32_t flag) {
    uint8_t frame[0x84];                                    // the original's `sub esp,0x84`: 4-byte slot + the 0x80-byte ZString
    uint8_t* const tmp = frame + 4;
    h2::callThis<uint32_t>(0x005B2900, tmp);
    h2::vcall<uint32_t>(self, 112, A(tmp), flag);
    h2::callThis<uint32_t>(0x005B2A60, out, A(tmp));
    h2::callThis<uint32_t>(0x005B28D0, tmp);
    return A(out);
}

} // namespace h2::impl
