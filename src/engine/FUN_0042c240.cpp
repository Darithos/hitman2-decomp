// FUN_0042c240 -- 0x0042C240 -- constructor-style initializer: set the vtable pointer 0x0063F658 and zero the other fields of a 0x22-byte object. Returns this.
//
//   void* __thiscall FUN_0042c240(void* this);      // plain RET, no stack argument; EAX = this (`mov eax,ecx` is the first instruction, EAX is not written again)
//
//   this[0x00] = 0x0063F658 (vtable);  this[0x04] = this[0x08] = this[0x0C] = this[0x10] = this[0x14] = this[0x18] = this[0x1C] = 0 (dwords);  *(uint16_t*)(this+0x20) = 0;
//
// Decided from the asm and the callers (0x00422305 `lea ecx,[esi+0x2C] ; call`, 0x00447692 ...): __thiscall, ECX = the object, nothing pushed, no `add esp` after.
// The original writes through EAX (= this) with ECX = 0 as the zero source; the order of the stores is not observable (no calls). The word at +0x20 is a 16-bit store
// (`mov word ptr [eax+0x20],cx`).
// Verified in the function lab (tests/lab/FUN_0042c240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0042c240(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0063F658u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint16_t>(self, 0x20, 0u);
    return self;
}

} // namespace h2::impl
