// FUN_00404350 -- 0x00404350 -- configreader.cpp (census r1225, not in Ghidra): referenced only from data: vtable slots at 0x0063B5B0 / 0x0063B630 tables and the
// data dwords 0x0063B5E4 / 0x0063B664 (no direct caller). Removes every entry whose name equals `name` from the list object embedded at this+0x84:
//
//   uint32_t __thiscall FUN_00404350(void* this, const char* name);   // RET 4; ECX read first (`lea esi,[ecx+0x84]`), name at [esp+4]: thiscall
//
//   L = this+0x84;  if (L == 0) return <caller's EAX>;              // only for this == 0xFFFFFF7C (EAX never written on that path: entryEax)
//   it[3];  L->vf18(&it);                                            // [vtable+0x48], begin iteration (1 arg, frame evidence below)
//   for (e = L->vf21(&it); e; e = L->vf21(&it)) {                    // [vtable+0x54], next entry
//       if (0x00619070(0x005B3060(e), name) == 0) {                  // 0x005B3060 = `mov eax,[ecx] ; ret` (thiscall getter); 0x00619070 cdecl (add esp,8) = compare
//           0x00403D70(e);                                           // `jmp 0x005B28D0`: thiscall, plain RET (destroys the entry's string)
//           L->vf17(&it);                                            // [vtable+0x44], remove current
//           if (p = [e+0xAF]) 0x004029D0(p);                         // cdecl (add esp,4): free
//       }
//   }
//   return 0;                                                        // EAX = the last vf21 result, tested in full (`test edi,edi`): 0
//
// Pop counts of the three virtual calls from the original's frame: each is followed by ESP-relative reads at the same offsets as before its push
// ([esp+8] / [esp+0xC] = the same 12-byte local, [esp+0x1C] = name) and the epilogue `pop ebx/edi/esi ; add esp,0xC ; ret 4` balances only if each pops its 1 argument.
// Receiver: the member object at this+0x84 (its own vtable; class not identified: receiver unknown slots 17/18/21).
// The 12-byte local `it` is the original's whole frame (`sub esp,0xC`, rule R2).
// Verified in the function lab (tests/lab/FUN_00404350.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00404350(void* self, uint32_t entryEax, uint32_t name) {
    const uintptr_t lp = reinterpret_cast<uintptr_t>(self) + 0x84;
    if (lp == 0) return entryEax;
    void* list = reinterpret_cast<void*>(lp);
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, it);
    void* e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 21, it)));
    while (e != nullptr) {
        const uint32_t key = h2::callThis<uint32_t>(0x005B3060, e);
        if (h2::callCdecl<uint32_t>(0x00619070, key, name) == 0) {
            h2::callThis<uint32_t>(0x00403D70, e);
            h2::vcall<uint32_t>(list, 17, it);
            const uint32_t p = h2::rd<uint32_t>(e, 0xAF);
            if (p != 0) h2::callCdecl<uint32_t>(0x004029D0, p);
        }
        e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 21, it)));
    }
    return 0u;
}

} // namespace h2::impl
