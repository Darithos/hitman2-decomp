// FUN_005ee980 -- 0x005EE980 -- sound.cpp: fill one record (allocated by 0x005FB560) from the arguments: record[0] = a3, record+0x18 = <function pointer 0x0066445C>(engine object, a1),
// record+4 = a5, record+8 = a6, record+0xC..+0x14 = the three dwords a2 points at. Does nothing (but still returns AL = 1) when a3 == 0 or this+0x49FC == 0.
//
//   uint32_t __thiscall FUN_005ee980(void* this, uint32_t a1, uint32_t* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18; a4 is never read
//
//   if (a3 == 0) return (entryEax & 0xFFFFFF00) | 1;        // `mov al,1` only
//   ecx = this[0x49FC]; if (ecx == 0) return (entryEax & 0xFFFFFF00) | 1;
//   rec = FUN_005fb560(ecx);                                 // __thiscall, no stack arg, plain RET; returns a pointer to the record
//   rec[0] = a3;
//   obj = *(uint32_t*)*(uint32_t*)g[0x006643D8] + 0x98 (read through two levels: ecx = [g]; edx = [ecx]; ecx = [edx+0x98]);
//   rec[0x18] = (*(fn*)0x0066445C)(obj, a1);                 // __thiscall, one stack arg, RET 4; the pointer in .data holds 0x00424310 (-> 0x004283E0)
//   rec[4] = a5;  rec[8] = a4' (= a6);  rec[0xC] = a2[0];  rec[0x10] = a2[1];  rec[0x14] = a2[2];
//   return (a2 & 0xFFFFFF00) | 1;                            // the last value written to EAX before `mov al,1` is the pointer a2 (`mov eax,[esp+0x10]`)
//
// entryEax: the two early exits and the final `mov al,1` keep the upper 24 bits of EAX (caller's EAX on the early exits, a2 on the main path). Callee 0x005FB560 / the function pointer do not
// reach EAX at the ret (overwritten). Globals: 0x006643D8 (pointer, read), 0x0066445C (function pointer in .data, read at the call). Size 99. Verified in tests/lab/FUN_005ee980.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ee980(void* self, uint32_t entryEax, uint32_t a1, void* a2, void* a3, uint32_t /*a4*/, uint32_t a5, uint32_t a6) {
    if (a3 == nullptr) return (entryEax & 0xFFFFFF00u) | 1u;
    void* const owner = h2::rdp(self, 0x49FC);
    if (owner == nullptr) return (entryEax & 0xFFFFFF00u) | 1u;
    void* const rec = h2::callThis<void*>(0x005FB560, owner);
    h2::wr<void*>(rec, 0, a3);
    void* const g = h2::gp(0x006643D8);
    void* const edx = h2::rdp(g, 0);
    void* const obj = h2::rdp(edx, 0x98);
    const uint32_t r = h2::callThis<uint32_t>(h2::g<uint32_t>(0x0066445C), obj, a1);
    h2::wr<uint32_t>(rec, 0x18, r);
    h2::wr<uint32_t>(rec, 4, a5);
    h2::wr<uint32_t>(rec, 8, a6);
    h2::wr<uint32_t>(rec, 0xC, h2::rd<uint32_t>(a2, 0));
    h2::wr<uint32_t>(rec, 0x10, h2::rd<uint32_t>(a2, 4));
    h2::wr<uint32_t>(rec, 0x14, h2::rd<uint32_t>(a2, 8));
    return ((uint32_t)(uintptr_t)a2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
