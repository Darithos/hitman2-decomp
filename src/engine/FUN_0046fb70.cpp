// FUN_0046fb70 -- 0x0046FB70 -- ziklnkobj.cpp: set two fields of a target record from two pointers: the first (a source for the sub-record at this+1) or "none" (0x7FFFFFFF stored at this+1),
// the second a 3-dword vector copied to this+0x25..+0x2D, or "none" (0x7FFFFFFF at this+0x25).
//
//   uint32_t __thiscall FUN_0046fb70(void* this, void* a, void* vec);   // RET 8 (both arguments popped; no direct caller read, vtable-style method)
//
//   if (a == 0) [this+1] = 0x7FFFFFFF; else 0x005C2080 (ECX = this+1, EDX = a, no stack argument, plain RET: copies 9 dwords from [EDX] to [ECX], `rep movsd`)
//   if (vec == 0) [this+0x25] = 0x7FFFFFFF; else { [this+0x25] = vec[0]; [this+0x29] = vec[1]; [this+0x2D] = vec[2]; }
// EDX is an INPUT of 0x005C2080 (true register convention for that callee): the call goes through a naked helper that loads ECX and EDX and resolves the address for the lab.
// EAX AT THE RET: vec == 0 path: `mov eax,[esp+0xC]` = vec = 0; otherwise vec[2] (`mov eax,[eax+8]`). Returns that.
// Verified in tests/lab/FUN_0046fb70.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_0046fb70_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// call 0x005C2080 with ECX = target this, EDX = src, no stack argument
__declspec(naked) uint32_t __fastcall FUN_0046fb70_CallB(void* /*ecx*/, void* /*edx*/) {
    __asm {
        push ecx
        push edx
        push 0x005C2080
        call FUN_0046fb70_Resolve
        add  esp, 4
        mov  eax, eax
        pop  edx
        pop  ecx
        call eax
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_0046fb70(void* self, void* /*edx*/, void* a, void* vec) {
    uint8_t* const p = reinterpret_cast<uint8_t*>(self);
    if (a == nullptr) h2::wr<uint32_t>(self, 1, 0x7FFFFFFFu);
    else FUN_0046fb70_CallB(p + 1, a);
    if (vec == nullptr) {
        h2::wr<uint32_t>(self, 0x25, 0x7FFFFFFFu);
        return 0u;
    }
    const uint32_t x = h2::rd<uint32_t>(vec, 0);
    h2::wr<uint32_t>(self, 0x25, x);
    const uint32_t y = h2::rd<uint32_t>(vec, 4);
    h2::wr<uint32_t>(self, 0x29, y);
    const uint32_t z = h2::rd<uint32_t>(vec, 8);
    h2::wr<uint32_t>(self, 0x2D, z);
    return z;
}

} // namespace h2::impl
