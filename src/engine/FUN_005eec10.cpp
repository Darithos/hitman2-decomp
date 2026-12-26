// FUN_005eec10 -- 0x005EEC10 -- sound.cpp: linear search of a table of record offsets for the first record whose name (at record+4) equals the string a3.
//
//   uint32_t __thiscall FUN_005eec10(void* this, uint32_t a1, uint32_t a2, const char* a3);     // RET 0xC; ECX read (EBP = this); result: the table element (a dword) found, or 0
//
//   base = [this+0x4A04]; if (base == 0 || a3 == 0 || *a3 == 0 || a2 == 0) return 0;            // `xor eax,eax`: all of EAX
//   table = base + a1;                                                                           // dword offsets of records relative to base
//   for (i = 0; i < a2; ++i) {                                                                   // unsigned compare (`jbe`, `jc`)
//       base = [this+0x4A04];                                                                    // re-read every iteration
//       if (FUN_005b2020(ECX = [table[i] + base + 4] + base, EDX = a3) == 0) return table[i];    // true register call (ECX and EDX inputs), plain RET; the element is re-read
//   }
//   return 0;
//
// pad 0x005EEC3E (2 bytes, `mov edi,edi`) is the loop-head alignment filler and is skipped here. Callee-EAX: only the callee's EAX == 0 is tested, the returned EAX is never the callee's.
// Callers: none direct (vtable-only / not checked). No global. Size 102. Verified in tests/lab/FUN_005eec10.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eec10(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, const char* a3) {
    typedef uint32_t(__fastcall * Fn)(uint32_t ecx, const char* edx);
    uint32_t base = h2::rd<uint32_t>(self, 0x4A04);
    if (base == 0 || a3 == nullptr || *a3 == 0) return 0u;
    const uint32_t table = base + a1;
    if (a2 == 0) return 0u;
    for (uint32_t i = 0; i < a2; ++i) {
        base = h2::rd<uint32_t>(self, 0x4A04);
        const uint32_t off = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(table)), 4 * i);
        const uint32_t rec = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(off + base)), 4) + base;
        if (reinterpret_cast<Fn>(h2::resolveCall(0x005B2020))(rec, a3) == 0)
            return h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(table)), 4 * i);
    }
    return 0u;
}

} // namespace h2::impl
