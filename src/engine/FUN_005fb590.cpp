// FUN_005fb590 -- 0x005FB590 -- (eventcontroller.cpp) finds the smallest (signed) key among the entries of the container object at this+8: starts with the limit L = [g_pSysInterface+0x38]
// (read through the .rdata pointer cell 0x006643D8, which holds the address 0x006A8C64 of the global), then, when [this+8] is non-null, calls its virtual method 0x48 (slot 18) to start an
// iteration (argument = the address of an iterator local) and repeatedly its method 0x54 (slot 21, same argument) which returns the next entry or 0; for each entry p the dword at p+8
// is compared (signed) with L and, when it is smaller, L = [p+8] -- except when the entry address p+8 equals the address of the local at the bottom of the frame (a sentinel the original
// compares with `lea ecx,[esp+8]`). *a1 = L.
//
//   uint32_t __thiscall FUN_005fb590(void* this, uint32_t* a1);   // RET 4; EAX = a1 (`mov eax,[esp+0x1c]`), full
//
// Frame: `sub esp,0x10`: local[0] (address compared with the entry), the iterator at local+4 (12 bytes for the callee, R2). Slots 18 / 21 read at offsets 0x48 / 0x54 of the receiver's own
// vtable (receiver class unknown: `receiver unknown slot 18, 21`); each call pushes one argument and the epilogue is ESP-relative, so each pops one.
// Verified in the function lab (tests/lab/FUN_005fb590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb590(void* self, void* /*edx*/, uint32_t* a1) {
    uint32_t local[4];                                                   // original: sub esp,0x10
    void* const cell = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006643D8)));
    void* const sys = h2::rdp(cell, 0);
    int32_t limit = h2::rd<int32_t>(sys, 0x38);
    void* recv = h2::rdp(self, 0x08);
    if (recv != nullptr) {
        h2::vcall<uint32_t>(recv, 18, &local[1]);
        recv = h2::rdp(self, 0x08);
        uint32_t entry = h2::vcall<uint32_t>(recv, 21, &local[1]);
        while (entry != 0) {
            const uint32_t p = entry + 8u;
            if (h2::rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0) < limit) {
                if (reinterpret_cast<uintptr_t>(&local[0]) != p) limit = h2::rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
            }
            recv = h2::rdp(self, 0x08);
            entry = h2::vcall<uint32_t>(recv, 21, &local[1]);
        }
    }
    *a1 = static_cast<uint32_t>(limit);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1));
}

} // namespace h2::impl
