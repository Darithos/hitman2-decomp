// FUN_00404a00 -- 0x00404A00 -- configreader.cpp (module guess; census r1225, no Ghidra function; referenced only as slot 2 of the vtables at
// 0x0063B5B0 and 0x0063B630 (dwords 0x0063B5B8 / 0x0063B638); no direct caller): classifies an id and returns the address of one of four
// .data names: the id's high word 0 / 1 / 2 selects directly; otherwise virtual slot 3 (+0xC) of this resolves the id to a record pointer, which is
// looked up in the three record tables of the object at [g_pSysInterface+0x1708] (base at +0x08 / +0x18 / +0x28, count at +0x0C / +0x1C / +0x2C,
// records of 12 bytes; unsigned range compares).
//
//   const char* __thiscall FUN_00404a00(uint32_t id);   // ECX = this (read only on the slot-3 path), RET 4
//
// EAX: always one of the .data addresses 0x00680EDC / 0x00680ED4 / 0x00680EC4 / 0x00680EBC (all 32 bits).
// Slot 3 (+0xC) pops 4: frame evidence: right after it the only ESP use is `pop esi ; ret 4`, which restores the ESI pushed at entry only if ESP is
// back at its pre-push value. receiver: this (its own vtable 0x0063B5B0 or 0x0063B630; the slot-3 targets of those classes were not read: the
// result is used as a pointer to compare only, so its EAX is fully used and the mock returns a full dword).
// Plain C++ (no naked body): no x87, no EDX use, no leftover stack. Globals: 0x006A8C64 (g_pSysInterface, read once).
// Size 161 (0x00404A00..0x00404AA0). Verified in tests/lab/FUN_00404a00.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00404a00(void* self, void* /*edx*/, uint32_t id) {
    const uint32_t hi = id >> 16;
    if (hi == 0) return (uint32_t)(uintptr_t)h2::gaddr(0x00680EDC);
    if (hi == 1) return (uint32_t)(uintptr_t)h2::gaddr(0x00680ED4);
    if (hi == 2) return (uint32_t)(uintptr_t)h2::gaddr(0x00680EC4);
    const uint32_t p = h2::vcall<uint32_t>(self, 3, id);
    void* const t = h2::rdp(h2::gp(0x006A8C64), 0x1708);
    const uint32_t b0 = h2::rd<uint32_t>(t, 0x08);
    if (p >= b0 && p < b0 + h2::rd<uint32_t>(t, 0x0C) * 12u) return (uint32_t)(uintptr_t)h2::gaddr(0x00680EDC);
    const uint32_t b1 = h2::rd<uint32_t>(t, 0x18);
    if (p >= b1 && p < b1 + h2::rd<uint32_t>(t, 0x1C) * 12u) return (uint32_t)(uintptr_t)h2::gaddr(0x00680ED4);
    const uint32_t b2 = h2::rd<uint32_t>(t, 0x28);
    if (p >= b2 && p < b2 + h2::rd<uint32_t>(t, 0x2C) * 12u) return (uint32_t)(uintptr_t)h2::gaddr(0x00680EC4);
    return (uint32_t)(uintptr_t)h2::gaddr(0x00680EBC);
}

} // namespace h2::impl
