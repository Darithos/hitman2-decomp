// FUN_00619300 -- 0x00619300 -- renderbase.cpp: scalar deleting destructor of a small registry-key holder (vtable 0x00663F9C stored at [this]).
//
//   uint32_t __thiscall FUN_00619300(void* this, uint32_t flags);   // RET 4; EAX = this on every path
//
//   key = [this+5] (UNALIGNED dword);  [this] = 0x00663F9C;
//   if (key) RegCloseKey(key);                                // IAT slot 0x0063B004 (ADVAPI32!RegCloseKey, __stdcall, 1 argument), result ignored
//   if (flags & 1) {                                          // `test byte [esp+8],1`
//       a = [[0x006643CC]];                                   // 0x006643CC (.rdata) holds the ADDRESS 0x006A8C58 of a global that holds the allocator object pointer
//       if (a) a->vf3(this);                                  // `call [[a]+0xC]` with ONE pushed argument (slot 3 of the allocator object's vtable: receiver class unknown; the original
//                                                             //   only balances (`pop esi`) when the slot pops 4)
//       else   0x005A0D12(this);                              // __cdecl (plain RET, caller `add esp,4`): free(this); it never reads ECX (its `push ecx` is a slot)
//   }
//   return this;                                              // `mov eax,esi`: both calls' results are overwritten
// Verified in the function lab (tests/lab/FUN_00619300.cpp; the IAT slot is patched to a logging mock for the test). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00619300(void* self, void* /*edx*/, uint32_t flags) {
    const uint32_t key = h2::rd<uint32_t>(self, 5);
    h2::wr<uint32_t>(self, 0, 0x00663F9Cu);
    if (key) reinterpret_cast<uint32_t(__stdcall*)(uint32_t)>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B004)))(key);
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (flags & 1u) {
        void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (a) h2::vcall<uint32_t>(a, 3, me);
        else h2::callCdecl<uint32_t>(0x005A0D12, me);
    }
    return me;
}

} // namespace h2::impl
