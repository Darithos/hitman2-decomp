// ZAllocMany vtable slot 202 -- 0x004605C0 -- read this object's fields from a property reader `rd` (0x00460590); when the reader then answers "yes" (0x005C1330),
// and the owner's flag bit 10 is clear, run the update 0x00460600.
//
//   uint32_t __thiscall ZAllocMany_vf202(ZAllocMany* this, uint32_t a1, void* rd);          // RET 8; EAX = see below (the original has three different EAX results)
//
// 0x00460590(this, rd)                  (__thiscall, RET 4: read the float/word/dword fields at +0x72/+0x76/+0x78; result ignored)
// r = 0x005C1330(rd)                    (__thiscall on the reader, no stack args: reads a value; writes the full EAX on every path)
// if (r == 0) return r;                 (EAX = 0)
// p = *(this + 0x6E);  q = *(p + 8);  w = *(q + 0x3C);        (pointer chain; the dword at +0x6E is unaligned)
// if (w & 0x400) return p;              (shr edx,10 ; not dl ; test dl,1 ; jz end : bit 10 SET skips the call; EAX = p, the value loaded by `mov eax,[esi+0x6E]`)
// return 0x00460600(this);              (__thiscall, no stack args, plain RET; EAX = its result)
// a1 (the first stack dword) is ignored by the original. The 8 bytes of RET 8 are a1 and `rd`.
//
// EAX AT THE RET: 0 / p / the 0x00460600 result. 0x00460600 clobbers EAX itself (lea eax,[esp+8] ... mov eax,[esi]) before it ends in the result of its virtual call
// (slot 22), so the EAX the caller holds when calling it (= p) cannot leak into the result: a plain callThis is exact. 0x005C1330 writes EAX (mov eax,edx) on all 4 RET paths,
// so `test eax,eax` is a test of a fully defined value.
// Verified in the function lab (tests/lab/ZAllocMany_vf202.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf202(void* self, void* /*edx*/, uint32_t /*a1*/, void* reader) {
    h2::callThis<void>(0x00460590, self, reader);
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, reader);
    if (r == 0) return r;
    void* const p = rdp(self, 0x6E);
    void* const q = rdp(p, 8);
    const uint32_t w = rd<uint32_t>(q, 0x3C);
    if (w & 0x400u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    return h2::callThis<uint32_t>(0x00460600, self);
}

} // namespace h2::impl
