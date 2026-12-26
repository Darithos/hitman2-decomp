// ZGEOM vtable slot 112 -- 0x0043C450 -- return the geometry's name in a caller-supplied string: first let the owning object's sub-object fill the string (when it exists and is not
// the "current" one), then assign this+4's character string over it.
//
//   uint32_t __thiscall ZGEOM_vf112(ZGEOM* this, MYSTR* out, uint32_t flag);       // RET 8; EAX = the result of the final ~ZString (stack junk, see below)
//
//   X = *(*(this+8) + 0x50);                                  // two dependent loads
//   if (X != 0) {
//     if ((uint8_t)flag == 0) {                               // `test dl,dl`: only the low byte of the dword argument
//       e = *(g_pSysInterface + 0x98);                        // global 0x006A8C64 read ONCE
//       if (*(X + 0x54) == *(e + 0xAD8)) goto second;         // already the engine's current one: skip the call
//     }
//     (*(X + 0x54))->vf112(out, flag);                        // slot +0x1C0, __thiscall, two stack args (out, flag as the full dword); result dead
//     ZString s1;  callThis(0x005B2980, &s1, 0x00683514);     // ZString::ZString(const char*)   (RET 4; argument = the ADDRESS of a .rdata string)
//     callThis(0x005B2C70, out, &s1);                         // ZString::operator=(const ZString&)   (RET 4)
//     callThis(0x005B28D0, &s1);                              // ~ZString
//   }
//   second:
//   ZString s2;  callThis(0x005B2980, &s2, *(uint32_t*)(this+4));   // ZString(const char*) from the char pointer at this+4
//   callThis(0x005B2C70, out, &s2);                           // out = s2
//   return callThis(0x005B28D0, &s2);                         // ~ZString: its result is EAX
//
// EAX AT THE RET: the result of ~ZString (0x005B28D0), the last call: it does `mov eax,[ecx]` first and returns that (the string's character pointer = its own inline buffer on the stack)
// or a free call's result: stack JUNK in the original that cannot be bit-identical in a reimplementation (different frame). The call is reproduced and its result returned; with the
// mocked destructor of the lab it is compared exactly. Callee-EAX: the destructor writes all of EAX on every path; the result of the slot-112 call is dead.
// R2: the original's frame is `sub esp,0x100` = two 0x80-byte ZString locals (s1 at +0, s2 at +0x80). Global: 0x006A8C64 (pointer, h2::gp); 0x00683514 passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZGEOM_vf112.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGEOM_vf112(void* self, void* /*edx*/, void* out, uint32_t flag) {
    uint8_t frame[0x100];                                   // the original's `sub esp,0x100`: s1 = frame, s2 = frame + 0x80
    uint8_t* const s1 = frame;
    uint8_t* const s2 = frame + 0x80;
    void* const x = rdp(rdp(self, 8), 0x50);
    if (x) {
        bool skip = false;
        if (static_cast<uint8_t>(flag) == 0) {
            void* const e = rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t cur = rd<uint32_t>(x, 0x54);
            skip = (cur == rd<uint32_t>(e, 0xAD8));
        }
        if (!skip) {
            h2::vcall<uint32_t>(rdp(x, 0x54), 112, A(out), flag);
            h2::callThis<uint32_t>(0x005B2980, s1, A(h2::gaddr(0x00683514)));
            h2::callThis<uint32_t>(0x005B2C70, out, A(s1));
            h2::callThis<uint32_t>(0x005B28D0, s1);
        }
    }
    h2::callThis<uint32_t>(0x005B2980, s2, rd<uint32_t>(self, 4));
    h2::callThis<uint32_t>(0x005B2C70, out, A(s2));
    return h2::callThis<uint32_t>(0x005B28D0, s2);
}

} // namespace h2::impl
