// ZConditionList vtable slot 5 -- 0x0046F1B0 -- save-game writer: stream the base part (0x00444EA0), a temporary list object, the condition-list fields and its array of 16-byte entries
// into the stream (arg 1, an object whose vtable provides the raw write at +0x10 and a value write at +0xC).
//
//   uint32_t __thiscall ZConditionList_vf005(ZConditionList* this, ZSaveGame* stream);       // RET 4; EAX = (EAX of 0x005DE610 & 0xFFFFFF00) | 1, see below
//
// callThis(0x00444EA0, this, stream);                                       // base writer (RET 4), result dead
// stream.vf3(this[0x20]);                                                    // vtable +0xC, __thiscall, ONE stack arg (RET 4), results of every stream method are dead
// char tmp[0x18];  +0 = vtable 0x00648118, +4/+8/+0xC = 0, byte +0x14 = 0        // the original's `sub esp,0x18` frame slot (R2: the callee 0x0046D2A0 may write all of it)
// callThis(0x0046D2A0, this, &tmp);                                         // RET 4: fills the list object
// stream.vf3(tmp[0x10]);   stream.vf4(tmp[4], tmp[0x10] (RE-READ));          // vtable +0x10, two stack args (RET 8): (first, second) = (tmp+4's value, tmp+0x10's value)
// operator<< chain (0x0042BDC0 = int, 0x0042BE00 = bool, 0x0042BE80 = float*, all __thiscall RET 4 and all `mov eax,esi` = they return their receiver; the NEXT call's receiver is the
// previous call's RESULT, except where the original reloads the stream):
//   (the values are read BEFORE the first call, in this order: [0x34] [0x30] byte[0x38] [0x2C])
//   s = stream << [0x2C] << [0x30] << [0x34] << (byte[0x38] as bool)
//   t3E = [0x3E]; tmp2 = s; callThis(0x005E5F20, &tmp2, this + 0x3A)   (RET 4: *(&tmp2) = [this+0x3A]);   // a stack slot that the later calls read as their int argument
//   s = stream << (byte[0x39] as bool) << tmp2 << t3E
//   v52 = [0x52]; s = stream << float*(this+0x46) << v52
//   v62 = [0x62]; v56 = [0x56]; s = stream << v56 << v62
//   n = [0x56]; for (i = 0, off = 0; n > 0 && ...; ) do { stream << [[0x5A] + off + 0xC]; stream << [[0x5A] + off + 4]; n = [0x56] (RE-READ); ++i; off += 0x10; } while (i < n);   // signed compare
// callThisEax0(0x005DE610, &tmp, EAX = n)                                    // the temporary's destructor, RET 0
// return (that EAX & 0xFFFFFF00) | 1;                                        // `mov al,1`: ONLY AL is written after the call
//
// EAX AT THE RET (callee-EAX): the last instruction that writes EAX is `mov al,1`; the rest of EAX is whatever 0x005DE610 leaves: it starts with `mov al,[ecx+0x14]` and, on a path that
// frees a buffer, ends with the result of 0x005F4400, but it never writes the upper 24 bits on the plain paths, i.e. they are the EAX at ITS ENTRY: the last value loaded from [this+0x56]
// (`mov eax,[esi+0x56]` at the loop end, or at 0x0046F2B3 when the loop is skipped). The call goes through a naked thunk (CallThisEax0) that loads ECX = &tmp and EAX = n like the original;
// the lab mock is a naked pass-through that sometimes returns its ENTRY EAX unchanged. Results of 0x00444EA0 / 0x0046D2A0 / the stream methods are dead. The chain callees
// 0x0042BDC0/0x0042BE00/0x0042BE80 write EAX = receiver on their only path (read in the asm).
// The original also stores ESP into its own argument slot (`mov [esp+0x40],esp`, `mov [esp+0x3c],esp`): the caller's pushed argument, not observable after the RET 4. The MSVC 6
// exception frame (push -1 / handler / fs:[0]) is not reproduced. Verified in the function lab (tests/lab/ZConditionList_vf005.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZConditionList_vf005_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00444EA0, self, stream);
    h2::vcall<uint32_t>(stream, 3, rd<uint32_t>(self, 0x20));

    alignas(4) uint8_t tmp[0x18];
    wr<uint32_t>(tmp, 0x4, 0u);
    wr<uint32_t>(tmp, 0x8, 0u);
    wr<uint32_t>(tmp, 0xC, 0u);
    wr<uint8_t>(tmp, 0x14, 0);
    wr<uint32_t>(tmp, 0x0, 0x00648118u);
    h2::callThis<uint32_t>(0x0046D2A0, self, A(tmp));

    h2::vcall<uint32_t>(stream, 3, rd<uint32_t>(tmp, 0x10));
    const uint32_t second = rd<uint32_t>(tmp, 0x10);
    const uint32_t first = rd<uint32_t>(tmp, 0x4);
    h2::vcall<uint32_t>(stream, 4, first, second);

    const uint32_t d3 = rd<uint32_t>(self, 0x34);
    const uint32_t d2 = rd<uint32_t>(self, 0x30);
    const uint32_t d4 = rd<uint8_t>(self, 0x38);
    const uint32_t d1 = rd<uint32_t>(self, 0x2C);
    uint32_t s = h2::callThis<uint32_t>(0x0042BDC0, stream, d1);
    s = h2::callThis<uint32_t>(0x0042BDC0, P(s), d2);
    s = h2::callThis<uint32_t>(0x0042BDC0, P(s), d3);
    s = h2::callThis<uint32_t>(0x0042BE00, P(s), d4);

    const uint32_t t3E = rd<uint32_t>(self, 0x3E);
    uint32_t tmp2 = s;                                      // the pushed ECX; overwritten by 0x005E5F20 (*(&tmp2) = [this+0x3A])
    h2::callThis<uint32_t>(0x005E5F20, &tmp2, A(o + 0x3A));
    const uint32_t b39 = rd<uint8_t>(self, 0x39);
    s = h2::callThis<uint32_t>(0x0042BE00, stream, b39);
    s = h2::callThis<uint32_t>(0x0042BDC0, P(s), tmp2);
    s = h2::callThis<uint32_t>(0x0042BDC0, P(s), t3E);

    const uint32_t v52 = rd<uint32_t>(self, 0x52);
    s = h2::callThis<uint32_t>(0x0042BE80, stream, A(o + 0x46));
    s = h2::callThis<uint32_t>(0x0042BDC0, P(s), v52);

    const uint32_t v62 = rd<uint32_t>(self, 0x62);
    const uint32_t v56 = rd<uint32_t>(self, 0x56);
    s = h2::callThis<uint32_t>(0x0042BDC0, stream, v56);
    s = h2::callThis<uint32_t>(0x0042BDC0, P(s), v62);

    uint32_t n = rd<uint32_t>(self, 0x56);
    if (static_cast<int32_t>(n) > 0) {
        int32_t i = 0;
        uint32_t off = 0;
        do {
            const uint32_t arr1 = rd<uint32_t>(self, 0x5A);
            const uint32_t w1 = rd<uint32_t>(P(arr1 + off), 0xC);
            h2::callThis<uint32_t>(0x0042BDC0, stream, w1);
            const uint32_t arr2 = rd<uint32_t>(self, 0x5A);
            const uint32_t w2 = rd<uint32_t>(P(arr2 + off), 0x4);
            h2::callThis<uint32_t>(0x0042BDC0, stream, w2);
            n = rd<uint32_t>(self, 0x56);
            ++i;
            off += 0x10u;
        } while (i < static_cast<int32_t>(n));
    }
    const uint32_t r = ZConditionList_vf005_CallThisEax0(h2::resolveCall(0x005DE610), A(tmp), n);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
