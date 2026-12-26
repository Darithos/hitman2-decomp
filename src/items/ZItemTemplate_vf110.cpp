// ZItemTemplate vtable slot 110 -- 0x00472B90 -- stream the template's fields through the archive object `ar` (ESI in the original).
//
//   uint32_t __thiscall ZItemTemplate_vf110(ZItemTemplate* this, void* ar);   // RET 4; EAX = the result of the LAST call (0x005BF900), NOT void
//
//   0x0043F860(this, ar)                                  base part (__thiscall on this, 1 stack arg)
//   0x005C0460(ar, this+0x5C, 1)   0x005C0460(ar, this+0x60, 1)               (__thiscall on ar, 2 stack args)
//   0x005C0240(ar, this+0x64, 1)   0x005C0240(ar, this+0x68, 1)   0x005C0240(ar, this+0x6C, 1)   (0x005C0240 is a `jmp 0x005C0460` thunk; same convention)
//   if (low byte of 0x005BF8E0(ar) == 0x0B) 0x005C0240(ar, this+0x78, 1)     (only AL is compared)
//   return 0x005BF900(ar);                                (__thiscall on ar, no stack args; its EAX stays in EAX at the RET)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original (only `mov ecx,esi` and the not-taken/taken `jnz` in between), the result of the 0x005C0240 call at
// this+0x78 when the 0x005BF8E0 type byte was 0x0B, otherwise the full result of the 0x005BF8E0 call (whose AL was compared with 0x0B). A C++ call cannot choose EAX, so the call goes
// through a small naked thunk that loads ECX and EAX (that value) first.
// Verified in the function lab (tests/lab/ZItemTemplate_vf110.cpp), full EAX compared on both paths; the lab's 0x005BF900 mock returns the partial EAX about half the time.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemTemplate_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItemTemplate_vf110(void* self, void* /*edx*/, void* ar) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0043F860, self, ar);
    h2::callThis<uint32_t>(0x005C0460, ar, base + 0x5Cu, 1u);
    h2::callThis<uint32_t>(0x005C0460, ar, base + 0x60u, 1u);
    h2::callThis<uint32_t>(0x005C0240, ar, base + 0x64u, 1u);
    h2::callThis<uint32_t>(0x005C0240, ar, base + 0x68u, 1u);
    h2::callThis<uint32_t>(0x005C0240, ar, base + 0x6Cu, 1u);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, ar);                                    // only AL is compared, but the whole value stays in EAX
    if ((r & 0xFFu) == 0x0Bu)
        r = h2::callThis<uint32_t>(0x005C0240, ar, base + 0x78u, 1u);
    return ZItemTemplate_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ar)), r);
}

} // namespace h2::impl
