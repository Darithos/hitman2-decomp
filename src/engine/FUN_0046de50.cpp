// FUN_0046de50 -- 0x0046DE50 -- store a value into field +0xC of a 16-byte array element and, unless the element's +4 field IS g_pSysInterface+0x38, copy that dword
// (the current time/tick at sys+0x38) into the element's +4 field. The array pointer is the dword at this+0x5A (an unaligned field). Returns the address of the element's +4 field.
//
//   uint32_t __thiscall FUN_0046de50(void* this, uint32_t index, uint32_t value);     // RET 8; EAX = &elem[index].f4 (all of EAX, `lea eax,[eax+ecx+4]`)
//
//   off  = index << 4
//   *(uint32_t*)([this+0x5A] + off + 0xC) = value
//   sys  = [0x006A8C64]                                   // g_pSysInterface, read AFTER the store
//   p    = [this+0x5A] + off + 4                          // [this+0x5A] is RE-READ after the store (it may alias the stored field)
//   if (p != sys + 0x38) *(uint32_t*)p = *(uint32_t*)(sys + 0x38)
//   return p
//
// Convention from the asm (ECX read before written, two stack arguments, RET 8) and the four callers (0x0046DF53, 0x0046E227, 0x0046E2E3, 0x0046E536: `push value ; push index ; mov ecx,this ; call`).
// Global read: 0x006A8C64 (a pointer, dereferenced only when p != sys+0x38). Verified in the function lab (tests/lab/FUN_0046de50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline void* at(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall FUN_0046de50(void* self, void* /*edx*/, uint32_t index, uint32_t value) {
    const uint32_t off = index << 4;
    const uint32_t base1 = h2::rd<uint32_t>(self, 0x5A);
    h2::wr<uint32_t>(at(off + base1), 0xC, value);
    const uint32_t sysField = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gp(0x006A8C64))) + 0x38u;
    const uint32_t base2 = h2::rd<uint32_t>(self, 0x5A);
    const uint32_t p = off + base2 + 4u;
    if (p != sysField) h2::wr<uint32_t>(at(p), 0, h2::rd<uint32_t>(at(sysField), 0));
    return p;
}

} // namespace h2::impl
