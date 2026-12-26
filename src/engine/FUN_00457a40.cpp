// FUN_00457a40 -- 0x00457A40 -- reads fifteen dwords from a load stream into this+0x08, +0x0C, +0x10 and then twelve more at this+0x14, +0x1C, ... (step 8; the +4 halves are not touched).
//
//   uint32_t __thiscall FUN_00457a40(void* this, void* stream);   // RET 4; EAX = the result of the LAST 0x0042BDE0 call
//   stream >> (int*)(this+0x08) ; stream >> (int*)(this+0x0C) ; stream >> (int*)(this+0x10) ;
//   for (p = this+0x14, n = 12; n != 0; --n, p += 8) stream >> (int*)p ;
//   0x0042BDE0: thiscall on the stream, 1 stack argument (the address), RET 4; it writes all of EAX (returns the stream, read earlier), so the plain result is returned.
// The loop counter EBX (12) is a callee-saved register of the original; the C++ loop is the same. Verified in tests/lab/FUN_00457a40.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00457a40(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDE0, stream, (uint32_t)(uintptr_t)((uint8_t*)self + 0x08));
    h2::callThis<uint32_t>(0x0042BDE0, stream, (uint32_t)(uintptr_t)((uint8_t*)self + 0x0C));
    h2::callThis<uint32_t>(0x0042BDE0, stream, (uint32_t)(uintptr_t)((uint8_t*)self + 0x10));
    uint8_t* p = (uint8_t*)self + 0x14;
    uint32_t r = 0;
    for (int n = 12; n != 0; --n) {
        r = h2::callThis<uint32_t>(0x0042BDE0, stream, (uint32_t)(uintptr_t)p);
        p += 8;
    }
    return r;
}

} // namespace h2::impl
