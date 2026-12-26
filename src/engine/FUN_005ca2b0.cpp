// FUN_005ca2b0 -- 0x005CA2B0 -- vtable entry 0x0065F668 (table starting at 0x0065F640): first element (dword) of the tagged container that this+4 points to.
//
//   uint32_t __thiscall FUN_005ca2b0(void* this);         // plain RET, no stack argument (only referenced from the vtable at 0x0065F668: no direct caller); ECX read
//
//   c = [this+4] ; h = [c+4]
//   h < 0 (sign bit set)  :  h & 0x40000000  ->  return [ c + [c+0x10]*4 + 0x14 ]
//                            otherwise       ->  return [c+0x10]
//   h >= 0                :  the original does `xor eax,eax ; mov eax,[eax]` = a read of address 0, i.e. it FAULTS. Reproduced as a volatile read of address 0
//                            (the same access violation in the game); the lab cannot drive that path (page 0 cannot be mapped), see the test header.
// EAX AT THE RET: the loaded dword, in full.
// Verified in the function lab (tests/lab/FUN_005ca2b0.cpp) on the two non-faulting paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca2b0(void* self, void* /*edx*/) {
    void* const c = h2::rdp(self, 4);
    const uint32_t h = h2::rd<uint32_t>(c, 4);
    if (static_cast<int32_t>(h) < 0) {
        if (h & 0x40000000u) {
            const uint32_t addr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c)) + h2::rd<uint32_t>(c, 0x10) * 4u + 0x14u;
            return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), 0);
        }
        return h2::rd<uint32_t>(c, 0x10);
    }
    return *static_cast<volatile const uint32_t*>(nullptr);     // xor eax,eax ; mov eax,[eax]  (access violation in the original)
}

} // namespace h2::impl
