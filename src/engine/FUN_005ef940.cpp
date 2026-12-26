// FUN_005ef940 -- 0x005EF940 -- sound-engine object vtable slot 31 (vtables 0x00661420 / 0x00661810: 0x0066149C / 0x0066188C; no direct caller): store the float `v` into field +8 of record
// number `idx` of the 0xA4-byte record table of the sub-object at this+0x4A00.
//
//   uint32_t __thiscall FUN_005ef940(void* this, uint32_t idx, float v);        // RET 8; EAX: see below
//
//   obj = [this+0x4A00];   if (obj == 0)                 return <caller's EAX>;     // `jz ret` before any write to EAX
//   if (idx == 0xFFFFFFFF)                               return idx;                // EAX = idx (`mov eax,[esp+4]` came first)
//   if (idx >= [obj+0x11E9])      /* unsigned, jnc */    return idx;
//   tbl = [obj+0x11F9];   [tbl + idx*0xA4 + 8] = v;      return idx * 0xA4;         // `imul eax,eax,0xa4` (32-bit), the store is `fld [esp+8] ; fstp [ecx+eax+8]`
//
// R1: the first path never writes EAX, so the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX); the others return idx / idx*0xA4 in full.
// The float goes through FLD m32 / FSTP m32 in the original: that is bit-exact except that a signalling NaN comes out quieted (bit 22 set), so it is stored as the raw dword through
// h2::x87QuietF32 (the same value). The count at obj+0x11E9 and the table pointer at obj+0x11F9 are unaligned fields (packed struct): read with memcpy accessors.
// Convention decided from the asm (ECX read first, RET 8: two stack arguments); the only references are the two vtable slots.
// Verified in the function lab (tests/lab/FUN_005ef940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ef940(void* self, uint32_t entryEax, uint32_t idx, uint32_t vbits) {
    void* const obj = h2::rdp(self, 0x4A00);
    if (obj == nullptr) return entryEax;
    if (idx == 0xFFFFFFFFu) return idx;
    if (idx >= h2::rd<uint32_t>(obj, 0x11E9)) return idx;
    void* const tbl = h2::rdp(obj, 0x11F9);
    const uint32_t off = idx * 0xA4u;
    h2::wr<uint32_t>(tbl, static_cast<uintptr_t>(off) + 8, h2::x87QuietF32(vbits));
    return off;
}

} // namespace h2::impl
