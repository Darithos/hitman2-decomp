// ZLNKWHANDS vtable slot 295 -- 0x00484630 -- copy a 3-dword vector into the caller's buffer: this+0x3E9 when the reference at this+0x2CC resolves, else the vector of the sub-object at this+0x2B8.
//
//   uint32_t __thiscall ZLNKWHANDS_vf295(ZLNKWHANDS* this, uint32_t* out);          // RET 4; EAX = see below
//
// sub = this + 0x293;
// ref = 0x0046FDD0(sub);                                         // __thiscall, no stack args: [sub+0x39] (this+0x2CC)
// if (ref != 0 && 0x00424330([0x006A8C64]->0x98 /*ECX*/, ref) != 0) {       // GeomRefToPtr; only tested
//     out[0] = this->0x3E9; out[1] = this->0x3ED; out[2] = this->0x3F1;     // each dword read and stored in this order (out may overlap this)
//     return (out & 0xFFFFFF00) | 1;                             // `mov eax,[esp+0xC]` (= out) ... `mov al,1`
// }
// v = 0x0046FD80(sub);                                           // __thiscall, no stack args: sub+0x25 unless [sub+0x25] == 0x7FFFFFFF, else 0 (EAX = the pointer)
// if (v == 0) return 0;                                          // `xor al,al` with EAX = 0 (from the failed test): EAX = 0
// out[0] = v[0]; out[1] = v[1]; w = v[2]; out[2] = w;            // `mov eax,[eax+8]`: EAX = w at the virtual call
// r = this.vf34(out);                                            // vtable +0x88, 1 stack arg
// return (r & 0xFFFFFF00) | 1;                                   // `mov al,1`: bits 8..31 = whatever vf34 returned
// Callee-EAX: only the last path returns a callee's bits 8..31 (this.vf34). The slot has 3 targets over the receiver's hierarchy and ZWINOBJSPRITEHOLDER_vf034 (0x005AEFC0) is LEAKY: it
// never writes EAX when [this+0x24] == 0 (returns the entry EAX) and otherwise leaves the EAX of its inner `call [eax]` (a destructor-like call). The call therefore goes through a naked thunk that
// preloads ECX = this, EDX = [this] and EAX = y2 (= the dword loaded by `mov eax,[eax+8]`) like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX. 0x0046FDD0 / 0x0046FD80 / 0x00424330 results are tested or copied from, never returned; all three write the whole of EAX (audit: not leaky).
// Global read: 0x006A8C64 (pointer, read once on the first path only; the engine object at +0x98 is only passed on). Verified in the function lab (tests/lab/ZLNKWHANDS_vf295.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, self ; mov edx, [ecx] ; mov eax, eaxIn ; push out ; call [edx+0x88]   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf295_CallVf34(void* self, void* out, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x88]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf295(void* self, void* /*edx*/, void* out) {
    const void* const sub = static_cast<uint8_t*>(self) + 0x293;
    const uint32_t ref = h2::callThis<uint32_t>(0x0046FDD0, sub);
    if (ref != 0u) {
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        if (h2::callThis<uint32_t>(0x00424330, eng, ref) != 0u) {
            const uint32_t x0 = h2::rd<uint32_t>(self, 0x3E9);
            h2::wr<uint32_t>(out, 0, x0);
            const uint32_t x1 = h2::rd<uint32_t>(self, 0x3ED);
            h2::wr<uint32_t>(out, 4, x1);
            const uint32_t x2 = h2::rd<uint32_t>(self, 0x3F1);
            h2::wr<uint32_t>(out, 8, x2);
            return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) & 0xFFFFFF00u) | 1u;
        }
    }
    const void* const v = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0046FD80, sub)));
    if (v == nullptr) return 0u;
    const uint32_t y0 = h2::rd<uint32_t>(v, 0);
    h2::wr<uint32_t>(out, 0, y0);
    const uint32_t y1 = h2::rd<uint32_t>(v, 4);
    h2::wr<uint32_t>(out, 4, y1);
    const uint32_t y2 = h2::rd<uint32_t>(v, 8);
    h2::wr<uint32_t>(out, 8, y2);
    const uint32_t r = ZLNKWHANDS_vf295_CallVf34(self, out, y2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
