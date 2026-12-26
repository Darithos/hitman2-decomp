// ZAllocMany constructor -- 0x0045FE10 -- run the base constructor 0x0043EFB0 with the same three arguments, then clear five dwords and one byte and set the ZAllocMany vtable.
//
//   ZAllocMany* __thiscall ZAllocMany_ctor(ZAllocMany* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x0043EFB0(this, a1, a2, a3)        (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x5C = this->0x60 = this->0x64 = this->0x68 = this->0x6C = 0     (five dword stores, in this order)
// this->0x72 = 0                      (BYTE store, `mov byte ptr [esi+0x72],al` with AL = 0: only one byte, the bytes around it are not touched)
// this->0x00 = 0x00646EE8             (dword: vtable of ZAllocMany)
// All stores come AFTER the base constructor call. Returns this (`mov eax, esi`; the `xor eax,eax` before the stores is only the source of the zeros).
// Verified in the function lab (tests/lab/ZAllocMany_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZAllocMany_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x5C, 0u);
    wr<uint32_t>(self, 0x60, 0u);
    wr<uint32_t>(self, 0x64, 0u);
    wr<uint32_t>(self, 0x68, 0u);
    wr<uint32_t>(self, 0x6C, 0u);
    wr<uint8_t>(self, 0x72, 0);
    wr<uint32_t>(self, 0x00, 0x00646EE8u);
    return self;
}

} // namespace h2::impl
