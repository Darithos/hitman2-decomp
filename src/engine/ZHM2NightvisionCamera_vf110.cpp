// ZHM2NightvisionCamera vtable slot 110 -- 0x004EEE10 -- read the camera's saved properties from a stream, then call 0x005BF900 on the stream.
//
//   uint32_t __thiscall ZHM2NightvisionCamera_vf110(ZHM2NightvisionCamera* this, void* stream);   // RET 4; EAX = the result of the LAST call (0x005BF900 on the stream), see below
//
// this->0x0C = 0x006AEEC4                                  (ClassInfo of ZHM2NightvisionCamera; stored BEFORE the base call)
// 0x004300F0(this, stream)                                 -- __thiscall, 1 stack argument (RET 4); result ignored (EAX is overwritten by the next argument setup)
// 0x005C0240(stream, this + 0x19B, 1)                      -- `jmp 0x005C0460` (RET 8): read 1 dword into this+0x19B
// this->0x19F = 0;  this->0x1A3 = 0                        (dwords, unaligned; stored BEFORE the next calls)
// r = 0x005BF8E0(stream)                                   -- __thiscall, no stack args: record type of the next item in AL
// if (AL(r) == 0x0B)  r = 0x005C0240(stream, this + 0x19F, 1)
// r = 0x005BF8E0(stream)
// if (AL(r) == 0x0B)  r = 0x005C0240(stream, this + 0x1A3, 1)
// return 0x005BF900(stream)                                -- __thiscall on the stream, no stack args
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the LAST call before it: the second 0x005C0240 when that one was made (taken branch), else the
// second 0x005BF8E0. A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZHM2NightvisionCamera_vf110_CallEax0).
// 0x005BF8E0 (its first instruction is `mov eax,[ecx+4]`) and 0x005C0460 (`movzx eax,..` on every path to its RET, read in decomp/lab/005C0460.asm) write ALL of EAX, so their results
// are plain values.
//
// Verified in the function lab (tests/lab/ZHM2NightvisionCamera_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2NightvisionCamera_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2NightvisionCamera_vf110(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 0x0C, 0x006AEEC4u);
    h2::callThis<uint32_t>(0x004300F0, self, stream);
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005C0240, stream, base + 0x19B, 1u);
    uint8_t* const f1 = base + 0x19F;
    uint8_t* const f2 = base + 0x1A3;
    wr<uint32_t>(f1, 0, 0u);
    wr<uint32_t>(f2, 0, 0u);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((r & 0xFFu) == 0x0Bu) r = h2::callThis<uint32_t>(0x005C0240, stream, f1, 1u);
    r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((r & 0xFFu) == 0x0Bu) r = h2::callThis<uint32_t>(0x005C0240, stream, f2, 1u);
    return ZHM2NightvisionCamera_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
