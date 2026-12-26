// ZGROUP::vf110 -- 0x0043F860 -- load the group's default values and, depending on the stream's mode, read optional fields from it.
//
//   uint32_t __thiscall ZGROUP_vf110(ZGROUP* this, Stream* stream);                    // RET 4; EAX = the result of the final 0x005BF900 call, see "EAX AT THE RET"
//
// Stream = the object with the mode getter 0x005BF8E0 (__thiscall, no args; the mode is AL, only AL is compared).
//   0x0047E340(stream)                    (__stdcall, 1 arg, an empty function: ret 4)
//   argSlot = 1;  if (mode == 3) 0x005C0460(stream, &argSlot, 1)       (read 1 dword into the caller's own ARGUMENT SLOT; the value is not used afterwards)
//   this->0x58 = 0x3F800000 (1.0f);  if (mode == 2) 0x005C0150(stream, this+0x58, 1)
//   this->0x30 |= 0x03000000
//   if (mode == 3) { 0x005C0460(stream, &l0, 1);  if (l0 == 0) this->0x30 &= 0xFEFFFFFF; }
//   if (mode == 3) { 0x005C0460(stream, &l0, 1);  if (l0 == 0) this->0x30 &= 0xFDFFFFFF; }
//   l1 = 0;  if (mode == 3) 0x005C0460(stream, &l1, 1)                 (l1 is never read afterwards)
//   return 0x005BF900(stream)                                          (__thiscall, no args)
// Every mode query is a fresh call of 0x005BF8E0 (5 calls in all, one before each `if`). 0x005C0460 and 0x005C0150 are __thiscall, 2 stack args (RET 8) and
// write one dword (count 1) through the pointer. The original's frame: two dwords of locals (l0 at -8, l1 at -4) and the argument slot above the return address.
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the previous call (nothing touches EAX between `call` and `mov ecx,esi; call 0x005BF900`; the
// `cmp al,3` only sets flags): the fifth 0x005C0460's full result when the fifth mode is 3, else the fifth 0x005BF8E0's full result (the `lea eax,[esp+0x10]` before the read call is
// overwritten by the callee, which always ends with `movzx eax,al`). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
//
// Verified in the function lab (tests/lab/ZGROUP_vf110.cpp): the pre-values of the slots the callee writes are logged, the 0x005BF900 mock is a naked pass-through that sometimes returns
// the entry EAX with only AL replaced, and the full EAX is compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGROUP_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf110(void* self, void* /*edx*/, void* stream) {
    uint32_t argSlot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));   // the original's argument slot holds the stream pointer on entry
    uint32_t loc[2] = {0u, 0u};                                                      // l0 = loc[0] (-8), l1 = loc[1] (-4): the original reserves 8 bytes
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callStd<uint32_t>(0x0047E340, stream);
    argSlot = 1u;
    if (h2::callThis<uint8_t>(0x005BF8E0, stream) == 3) h2::callThis<uint32_t>(0x005C0460, stream, &argSlot, 1u);
    wr<uint32_t>(self, 0x58, 0x3F800000u);
    if (h2::callThis<uint8_t>(0x005BF8E0, stream) == 2) h2::callThis<uint32_t>(0x005C0150, stream, p + 0x58, 1u);
    wr<uint32_t>(self, 0x30, rd<uint32_t>(self, 0x30) | 0x03000000u);
    if (h2::callThis<uint8_t>(0x005BF8E0, stream) == 3) {
        h2::callThis<uint32_t>(0x005C0460, stream, &loc[0], 1u);
        if (loc[0] == 0u) wr<uint32_t>(self, 0x30, rd<uint32_t>(self, 0x30) & 0xFEFFFFFFu);
    }
    if (h2::callThis<uint8_t>(0x005BF8E0, stream) == 3) {
        h2::callThis<uint32_t>(0x005C0460, stream, &loc[0], 1u);
        if (loc[0] == 0u) wr<uint32_t>(self, 0x30, rd<uint32_t>(self, 0x30) & 0xFDFFFFFFu);
    }
    loc[1] = 0u;
    uint32_t eax = h2::callThis<uint32_t>(0x005BF8E0, stream);                       // EAX the original carries into the last call: this result, or the read's result below
    if ((eax & 0xFFu) == 3u) eax = h2::callThis<uint32_t>(0x005C0460, stream, &loc[1], 1u);
    return ZGROUP_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), eax);
}

} // namespace h2::impl
