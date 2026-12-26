// ZConditionList vtable slot 6 -- 0x0046F320 -- save-game reader (counterpart of vf005): read the base part (0x00444F50), a size and a temporary list object, the condition-list fields
// and the array of 16-byte entries from the stream (arg 1, an object whose vtable provides the raw read at +0x18).
//
//   uint32_t __thiscall ZConditionList_vf006(ZConditionList* this, ZLoadGame* stream);       // RET 4; EAX = (EAX of 0x005DE610 & 0xFFFFFF00) | 1, see below
//
// callThis(0x00444F50, this, stream);                                       // base reader (RET 4), result dead
// uint32_t slot;                                                             // the original REUSES ITS OWN ARGUMENT SLOT (the a1 stack slot, initially = stream) as an int variable
// callThis(0x0042BDE0, stream, &slot);                                       // operator>>(int*) (RET 4: reads 4 bytes into *p)
// this[0x20] = slot;
// callThis(0x0042BDE0, stream, &slot);                                       // second int into the same slot
// char tmp[0x18]; +0 = vtable 0x00648118, +4/+8/+0xC = 0, byte +0x14 = 0     // `sub esp,0x18` frame slot (R2)
// callThis(0x005DE5E0, &tmp, slot);                                          // list object constructor / reserve(size)  (RET 4; ECX = the stack object)
// stream.vf6(tmp[4], slot (RE-READ));                                        // vtable +0x18, two stack args (RET 8): (first, second) = (the buffer pointer at tmp+4, the size)
// callThis(0x0046D5D0, this, &tmp);                                          // RET 4: consume the temporary
// operator>> chain (0x0042BDE0 = int*, 0x0042BE20 = bool*, 0x0042BEA0 = float*; all __thiscall RET 4 and `mov eax,esi` = they return their receiver; each next receiver is the previous result):
//   s = stream >> this+0x2C >> this+0x30 >> this+0x34 >> (bool*)this+0x38
//   s = stream >> (bool*)this+0x39 >> this+0x3A >> this+0x3E
//   s = stream >> (float*)this+0x46 >> this+0x52
//   s = stream >> this+0x56 >> this+0x62
// if ((int32_t)this[0x56] > 0) { i = 0; off = 0; do { stream >> ([this+0x5A] + off + 0xC); stream >> ([this+0x5A] + off + 4); n = this[0x56] (RE-READ); ++i; off += 0x10; } while (i < n); }
// callThisEax0(0x005DE610, &tmp, EAX = (n if the loop ran, else the result of the LAST chain call))     // the temporary's destructor, RET 0
// return (that EAX & 0xFFFFFF00) | 1;                                        // `mov al,1`: ONLY AL is written after the call
//
// EAX AT THE RET (callee-EAX): as in vf005, the upper 24 bits are whatever 0x005DE610 leaves (its entry EAX on the plain paths: it starts with `mov al,[ecx+0x14]`). The entry EAX is the last
// [this+0x56] load at the loop end (`mov eax,[esi+0x56]`), or, when the loop is skipped (`cmp [ebx],0; jle`), the result of the last chain call at 0x0046F425. The call goes through a naked
// thunk (CallThisEax0) that loads ECX and EAX like the original; the lab mock is a naked pass-through that sometimes returns its ENTRY EAX unchanged. The chain callees write EAX = receiver
// on their only path (read in the asm); the results of 0x00444F50 / 0x005DE5E0 / 0x0046D5D0 / the first two int reads / stream.vf6 are dead.
// The first two reads go through the stack slot of the argument: `slot` is initialised with the stream pointer like the original's slot (only an unmocked callee could observe it).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced. Verified in the function lab (tests/lab/ZConditionList_vf006.cpp).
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
__declspec(naked) uint32_t __stdcall ZConditionList_vf006_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00444F50, self, stream);

    volatile uint32_t slot = A(stream);
    h2::callThis<uint32_t>(0x0042BDE0, stream, A(const_cast<uint32_t*>(&slot)));
    wr<uint32_t>(self, 0x20, slot);
    h2::callThis<uint32_t>(0x0042BDE0, stream, A(const_cast<uint32_t*>(&slot)));

    alignas(4) uint8_t tmp[0x18];
    wr<uint32_t>(tmp, 0x4, 0u);
    wr<uint32_t>(tmp, 0x8, 0u);
    wr<uint32_t>(tmp, 0xC, 0u);
    wr<uint8_t>(tmp, 0x14, 0);
    wr<uint32_t>(tmp, 0x0, 0x00648118u);
    h2::callThis<uint32_t>(0x005DE5E0, tmp, slot);

    const uint32_t size = slot;
    const uint32_t buf = rd<uint32_t>(tmp, 0x4);
    h2::vcall<uint32_t>(stream, 6, buf, size);
    h2::callThis<uint32_t>(0x0046D5D0, self, A(tmp));

    uint32_t s = h2::callThis<uint32_t>(0x0042BDE0, stream, A(o + 0x2C));
    s = h2::callThis<uint32_t>(0x0042BDE0, P(s), A(o + 0x30));
    s = h2::callThis<uint32_t>(0x0042BDE0, P(s), A(o + 0x34));
    s = h2::callThis<uint32_t>(0x0042BE20, P(s), A(o + 0x38));

    s = h2::callThis<uint32_t>(0x0042BE20, stream, A(o + 0x39));
    s = h2::callThis<uint32_t>(0x0042BDE0, P(s), A(o + 0x3A));
    s = h2::callThis<uint32_t>(0x0042BDE0, P(s), A(o + 0x3E));

    s = h2::callThis<uint32_t>(0x0042BEA0, stream, A(o + 0x46));
    s = h2::callThis<uint32_t>(0x0042BDE0, P(s), A(o + 0x52));

    s = h2::callThis<uint32_t>(0x0042BDE0, stream, A(o + 0x56));
    s = h2::callThis<uint32_t>(0x0042BDE0, P(s), A(o + 0x62));

    uint32_t entryEax = s;
    if (rd<int32_t>(self, 0x56) > 0) {
        int32_t i = 0;
        uint32_t off = 0;
        do {
            const uint32_t arr1 = rd<uint32_t>(self, 0x5A);
            h2::callThis<uint32_t>(0x0042BDE0, stream, arr1 + off + 0xCu);
            const uint32_t arr2 = rd<uint32_t>(self, 0x5A);
            h2::callThis<uint32_t>(0x0042BDE0, stream, arr2 + off + 0x4u);
            const uint32_t n = rd<uint32_t>(self, 0x56);
            entryEax = n;
            ++i;
            off += 0x10u;
        } while (i < static_cast<int32_t>(entryEax));
    }
    const uint32_t r = ZConditionList_vf006_CallThisEax0(h2::resolveCall(0x005DE610), A(tmp), entryEax);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
