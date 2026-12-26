// FUN_004579e0 -- 0x004579E0 -- writer counterpart of FUN_00457a40 (zmovement.cpp): writes this+0x08, +0x0C, +0x10 and then twelve more dwords at this+0x14, +0x1C, ... (step 8) to a stream.
//
//   uint32_t __thiscall FUN_004579e0(void* this, void* stream);   // RET 4; EAX = the result of the LAST 0x0042BDC0 call
//   stream << this[0x08] ; stream << this[0x0C] ; stream << this[0x10] ;
//   for (p = this+0x14, n = 12; n != 0; --n, p += 8) stream << *(uint32_t*)p ;
//   0x0042BDC0: operator<<(ZSaveGame*, int): thiscall on the stream, 1 stack argument (the VALUE), RET 4; it writes all of EAX (returns the stream, read), so the plain result is returned.
//   The original pushes the value through a "push ecx ; mov [esp],value" slot: the value is read from the object right before each call (nothing in between writes the object).
//   Alignment filler inside the size: lea ebx,[ebx] at 0x00457A1A (6 bytes, skipped by this C++ version).
// Verified in tests/lab/FUN_004579e0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004579e0(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x08));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x0C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x10));
    uint8_t* p = (uint8_t*)self + 0x14;
    uint32_t r = 0;
    for (int n = 12; n != 0; --n) {
        r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(p, 0));
        p += 8;
    }
    return r;
}

} // namespace h2::impl
