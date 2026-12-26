// ZActionArbiter vtable slot 82 -- 0x00461440 -- reset the arbiter state flags, copy an (empty/default) string into the name at +0x68 and finish with virtual slot 62.
//
//   uint32_t __thiscall ZActionArbiter_vf082(ZActionArbiter* this);        // plain RET; EAX = the result of this.vf62(0x10, 0), see below
//
//   callThis(0x00425D50, this);                          // CheckAndMakeStaticContainer (a tail jmp to the bare `ret` 0x00404C80), result dead
//   byte[0x1AD] = 1;  byte[0x1AE] = 1;  [0x1A9] = 0;  [0x111] = 0;  byte[0xEC] = 0;  [0xE8] = 0;      // (the last store is guarded in the original by `this+0xE8 != &local`: a stack address, never equal)
//   ZString str;                                        // 0x80-byte local on the stack (frame: `sub esp,0x84` = 4 bytes + the 0x80-byte string, up to the saved fs:[0])
//   callThis(0x005B2980, &str, 0x006A537C);              // ZString::ZString(const char*)   (RET 4; the argument is the ADDRESS of a global string)
//   callThis(0x005B2B60, this + 0x68, &str);             // ZString::operator=(const ZString&)   (RET 4)
//   callThis(0x005B28D0, &str);                          // ZString::~ZString()   (RET 0)
//   return this.vf62(0x10, 0);                           // slot +0xF8, __thiscall, TWO stack args (RET 8): args (0x10, 0)
//
// EAX AT THE RET (callee-EAX): the result of the virtual call. The receiver is `this` (any ZActionArbiter descendant) and a slot target may return without writing EAX, in which case EAX is what it
// was at the call: the vtable pointer (`mov eax,[esi]`). The call goes through a naked thunk that preloads ECX and EAX like the original (CallThisEax2); the lab mock sometimes returns its
// ENTRY EAX unchanged. R2: the string local is 0x80 bytes (the ZString constructors write the whole object; the frame sits between the compare slot and the saved fs:[0]).
// Globals: only 0x006A537C, passed by ADDRESS (h2::gaddr). The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZActionArbiter_vf082.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActionArbiter_vf082_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZActionArbiter_vf082(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00425D50, self);
    wr<uint8_t>(self, 0x1AD, 1);
    wr<uint8_t>(self, 0x1AE, 1);
    wr<uint32_t>(self, 0x1A9, 0u);
    wr<uint32_t>(self, 0x111, 0u);
    wr<uint8_t>(self, 0xEC, 0);
    wr<uint32_t>(self, 0xE8, 0u);
    uint8_t frame[0x84];                                    // the original's `sub esp,0x84`: [0..4) compare slot, [4..0x84) the ZString
    uint8_t* const str = frame + 4;
    h2::callThis<uint32_t>(0x005B2980, str, A(h2::gaddr(0x006A537C)));
    h2::callThis<uint32_t>(0x005B2B60, base + 0x68, A(str));
    h2::callThis<uint32_t>(0x005B28D0, str);
    const uint32_t vt = rd<uint32_t>(self, 0);
    return ZActionArbiter_vf082_CallThisEax2(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0xF8)), A(self), vt, 0x10u, 0u);
}

} // namespace h2::impl
