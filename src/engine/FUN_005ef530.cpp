// FUN_005ef530 -- 0x005EF530 -- sound.cpp: creates and initialises a sound-source record for a new handle: asks this+0x3E for a handle, gets the record through the engine,
// fills the defaults (two positions copied from a3 / a4) and asks this (slot 19) to register it; on refusal the record is destroyed and freed.
//
//   uint32_t __thiscall FUN_005ef530(void* this, uint32_t a1, uint32_t a2, const uint32_t* a3, const uint32_t* a4);   // RET 0x10; EAX = the handle h on success, 0 otherwise (full EAX)
//
//   h = 0x005F93B0(ecx = this+0x3E);  if (h == 0) return 0;                          // plain-RET thiscall, writes EAX on every path
//   rec = [0x00664450](ecx = engine, h);                                             // .rdata pointer cell (pristine 0x004242C0, __thiscall RET 4); engine = [[[0x006643D8]]+0x98] (cell -> g_pSysInterface)
//   rec[0x3C] &= ~8; rec[8] = -1; rec[0xC4] = 0; rec[0x64] = 0; rec[0x78] = rec[0x7C] = 1.0f; rec[0x40] = rec[0x44] = 360.0f; rec[0x68,0x48,0x4C,0x28,0x6C,0x80,0x5C,0x58] = 0; rec[8] = 1;
//   rec[0x3C] = 6; rec[0x74] = a2; rec[0x64] = [[[0x006643D8]]+0x14]; rec[4] = 3; rec[0x70] = a2;
//   rec[0x38] = [0x0066445C](ecx = engine, a1);                                     // .rdata pointer cell (pristine 0x00424310, __thiscall RET 4); engine re-read
//   rec[8] = 1; rec[0x28] = 0; rec[0x10..0x18] = a4[0..2]; rec[0x1C..0x24] = a3[0..2];
//   if ((uint8_t)this->slot19(rec) == 0) { 0x00454440(ecx = rec); 0x00454420(rec); return 0; }   // 0x4C / 4, one stack arg, only AL tested; dtor (plain RET thiscall) + operator delete (cdecl, `add esp,4`)
//   return h;
//
// The original's two `cmp eax,<stack temp> ; je` aliasing tests (rec+0x64 against the address of a local / of its own argument slot a2) can only be taken when the record lies on the
// stack, which the engine allocator never returns: written as plain stores (the first store of 0 is overwritten later; only the post-state is observable). receiver unknown slot 19
// (one pop: RET 4 in the sibling FUN_005ef680's verified reading). Convention __thiscall, RET 0x10 (vtable-only: xrefs are the data slots 0x00661518 / 0x00661908).
// Verified in the function lab (tests/lab/FUN_005ef530.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ef530(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, const void* a3, const void* a4) {
    const uint32_t h = h2::callThis<uint32_t>(0x005F93B0, (uint8_t*)self + 0x3E);
    if (h == 0) return 0u;
    void* const eng = h2::rdp(h2::rdp(h2::gp(0x006643D8), 0), 0x98);
    void* const rec = h2::callThis<void*>(h2::g<uint32_t>(0x00664450), eng, h);
    h2::wr<uint32_t>(rec, 0x3C, h2::rd<uint32_t>(rec, 0x3C) & 0xFFFFFFF7u);
    h2::wr<uint32_t>(rec, 0x08, 0xFFFFFFFFu);
    h2::wr<uint32_t>(rec, 0xC4, 0u);
    h2::wr<uint32_t>(rec, 0x64, 0u);
    h2::wr<uint32_t>(rec, 0x78, 0x3F800000u);   // 1.0f
    h2::wr<uint32_t>(rec, 0x7C, 0x3F800000u);
    h2::wr<uint32_t>(rec, 0x40, 0x43B40000u);   // 360.0f
    h2::wr<uint32_t>(rec, 0x44, 0x43B40000u);
    h2::wr<uint32_t>(rec, 0x68, 0u);
    h2::wr<uint32_t>(rec, 0x08, 1u);
    h2::wr<uint32_t>(rec, 0x48, 0u);
    h2::wr<uint32_t>(rec, 0x4C, 0u);
    h2::wr<uint32_t>(rec, 0x28, 0u);
    h2::wr<uint32_t>(rec, 0x6C, 0u);
    h2::wr<uint32_t>(rec, 0x80, 0u);
    h2::wr<uint32_t>(rec, 0x5C, 0u);
    h2::wr<uint32_t>(rec, 0x58, 0u);
    h2::wr<uint32_t>(rec, 0x3C, 6u);
    h2::wr<uint32_t>(rec, 0x74, a2);
    const uint32_t v14 = h2::rd<uint32_t>(h2::rdp(h2::gp(0x006643D8), 0), 0x14);
    h2::wr<uint32_t>(rec, 0x64, v14);
    h2::wr<uint32_t>(rec, 0x04, 3u);
    h2::wr<uint32_t>(rec, 0x70, a2);
    void* const eng2 = h2::rdp(h2::rdp(h2::gp(0x006643D8), 0), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(h2::g<uint32_t>(0x0066445C), eng2, a1);
    h2::wr<uint32_t>(rec, 0x38, r);
    h2::wr<uint32_t>(rec, 0x08, 1u);
    h2::wr<uint32_t>(rec, 0x28, 0u);
    for (int i = 0; i < 3; ++i) h2::wr<uint32_t>(rec, 0x10 + 4 * i, h2::rd<uint32_t>(a4, 4 * i));
    for (int i = 0; i < 3; ++i) h2::wr<uint32_t>(rec, 0x1C + 4 * i, h2::rd<uint32_t>(a3, 4 * i));
    if ((uint8_t)h2::vcall<uint32_t>(self, 19, rec) == 0) {   // [vtable+0x4C]
        h2::callThis<void>(0x00454440, rec);
        h2::callCdecl<void>(0x00454420, rec);
        return 0u;
    }
    return h;
}

} // namespace h2::impl
