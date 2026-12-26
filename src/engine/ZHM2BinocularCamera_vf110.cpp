// ZHM2BinocularCamera vtable slot 110 -- 0x004EB9E0 -- read the object's properties from a property stream: set the ClassInfo pointer, the base (ZCAMERA) read, seven ints at
// +0x19A .. +0x1B2 (stride 4), then four optional ints at +0x1B6, +0x1BA, +0x1BE, +0x1C2 (each cleared first, read only when the next record is of type 0x0B), then skip the rest
// of the record.
//
//   uint32_t __thiscall ZHM2BinocularCamera_vf110(ZHM2BinocularCamera* this, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// this->0x0C = 0x006AEDC0                                    (the static ClassInfo object; written BEFORE the first call)
// 0x004300F0(this, stream)                                   (__thiscall, RET 4: the ZCAMERA read; result unused)
// 0x005C0240(stream, this + 0x19A, 1) ... (this + 0x1B2, 1)  (a `jmp 0x005C0460` stub, __thiscall on the stream, RET 8: read 1 int; seven calls, results unused)
// this->0x1B6 = this->0x1BA = this->0x1BE = this->0x1C2 = 0  (four stores in that order, all BEFORE the first 0x005BF8E0 call)
// for off in { 0x1B6, 0x1BA, 0x1BE, 0x1C2 }:  t = 0x005BF8E0(stream);  if (AL(t) == 0x0B) r = 0x005C0240(stream, this + off, 1)     (peek the next record's type byte, read the int)
// return 0x005BF900(stream)                                  (skip the rest of the record)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF (or at one of its early exits) it returns with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. The EAX at its entry in the original is, when the LAST block (+0x1C2) took the 0x0B branch, the result of that 0x005C0240 call (0x005C0460 writes
// EAX fully on its only RET: `movzx eax,al` at 0x005C0535 on every path; read in decomp/lab/005C0460.asm) and otherwise the result of the last 0x005BF8E0 call (`mov eax,[ecx+4]` is its first
// instruction on every path; `cmp al,0xb ; jnz` does not touch EAX); only `mov ecx,edi` sits between them. So 0x005BF900 goes through a small naked thunk that loads ECX and EAX first
// (ZHM2BinocularCamera_vf110_CallEax0). The other callees need nothing: their results are overwritten before the next use. 0x005BF8E0 and 0x005C0240 write EAX independently of the EAX they are
// entered with, so their plain callThis results are exact. The function never returns the caller's entry EAX: no entryEax parameter.
// (The original also overwrites its own argument slot [esp+4] with this+0x1BE to reuse it later; the caller's popped argument is dead memory, nothing to reproduce.)
//
// Verified in the function lab (tests/lab/ZHM2BinocularCamera_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2BinocularCamera_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2BinocularCamera_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    const uint32_t st = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    wr<uint32_t>(self, 0x0C, 0x006AEDC0u);
    h2::callThis<uint32_t>(0x004300F0, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x19A, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x19E, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1A2, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1A6, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1AA, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1AE, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1B2, 1u);
    wr<uint32_t>(self, 0x1B6, 0u);
    wr<uint32_t>(self, 0x1BA, 0u);
    wr<uint32_t>(self, 0x1BE, 0u);
    wr<uint32_t>(self, 0x1C2, 0u);
    uint32_t t = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((t & 0xFFu) == 0x0Bu) h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1B6, 1u);
    t = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((t & 0xFFu) == 0x0Bu) h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1BA, 1u);
    t = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((t & 0xFFu) == 0x0Bu) h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1BE, 1u);
    t = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((t & 0xFFu) == 0x0Bu) {
        const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, b + 0x1C2, 1u);
        return ZHM2BinocularCamera_vf110_CallEax0(h2::resolveCall(0x005BF900), st, r);
    }
    return ZHM2BinocularCamera_vf110_CallEax0(h2::resolveCall(0x005BF900), st, t);
}

} // namespace h2::impl
