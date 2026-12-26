// FUN_005bda20 -- 0x005BDA20 -- the field at +0x54 of the object linked at this+0x50 (this object's parent), or 0 when there is no link.
//
//   uint32_t __thiscall FUN_005bda20(void* this);        // plain RET, no stack argument; EAX = [[this+0x50]+0x54], or 0 (the loaded null link itself)
//
//   p = this->0x50;  return p == 0 ? 0 : *(uint32_t*)(p + 0x54);
//
// EAX AT THE RET: `mov eax,[ecx+0x50] ; test eax,eax ; jnz ... ; ret` returns the loaded link (= 0) on the null path and `mov eax,[eax+0x54]` otherwise: the full EAX in both cases.
// Convention from the asm (ECX read first, plain RET) and the callers (Parent 0x0043EDEA, AttachGeom 0x0043FF3C, ...: nothing pushed): __thiscall, no stack arguments.
// Verified in the function lab (tests/lab/FUN_005bda20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bda20(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x50);
    if (p == 0u) return 0u;
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x54);
}

} // namespace h2::impl
