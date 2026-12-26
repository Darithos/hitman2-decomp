// ZTTFONT vtable slot 110 -- 0x004C3B70 -- load from a property stream: the ZFONT part first (0x004C05F0), skip a record (0x005BFA50), read one int, store it through 0x004C3BB0, skip again.
//
//   uint32_t __thiscall ZTTFONT_vf110(ZTTFONT* this, ZStream* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 1. callThis(0x004C05F0, this, stream)             (ZFONT_vf110, RET 4; it does not read ECX itself but passes it on; result ignored)
// 2. callThis(0x005BFA50, stream)                   (skip the current record; __thiscall, no stack args, plain RET; result ignored)
// 3. v = (uint32_t)stream; callThis(0x005C0240, stream, &v, 1)     (typed-value read, `jmp 0x005C0460`: __thiscall(stream, uint32_t* dst, int n), RET 8; the original's dst is its own
//                                                       first-argument slot, which holds the stream pointer: if the read does not write it, the value used below is the stream pointer)
// 4. r = callThis(0x004C3BB0, this, v)              (ZTTFONT setter, RET 4: stores v at +0x98, derives +0x9C/+0xA0/+0xA4; its EAX is `add eax,0x18` = written in full)
// 5. return 0x005BF900(stream)                      (__thiscall, no stack args, plain RET; the result stays in EAX)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result r of the 0x004C3BB0 call (only `mov ecx,esi` sits between). A C++ call cannot choose EAX, so the
// call goes through a small naked thunk that loads ECX and EAX first (ZTTFONT_vf110_CallEax0).
// R2: the callee 0x005C0460 reads exactly `count` (1) ints into dst: the original's slot is the 4-byte argument slot, v is 4 bytes.
// Verified in the function lab (tests/lab/ZTTFONT_vf110.cpp): the 0x005BF900 mock is a naked pass-through that sometimes returns the entry EAX with only AL replaced.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZTTFONT_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZTTFONT_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004C05F0, self, stream);
    h2::callThis<uint32_t>(0x005BFA50, stream);
    uint32_t v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x005C0240, stream, &v, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x004C3BB0, self, v);
    return ZTTFONT_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
