// FUN_0042a070 -- 0x0042A070 -- geombuffer.cpp: walk a linked list of 16-byte nodes (three payload dwords + the next pointer at +0xC) and call 0x0042A0C0 on every payload dword.
//
//   uint32_t __thiscall FUN_0042a070(void* this, uint32_t* node, uint32_t x);   // RET 8; ECX = this is loaded for the calls but 0x0042A0C0 never reads it
//
//   if (!node) return entryEax;                // `jz` straight to the pops: EAX is never written on this path = the CALLER's EAX (entryEax, the hook stub passes it in EDX)
//   do {
//       0x0042A0C0(node + 0, [node + 0], x);   // __stdcall, RET 12: (address of the dword, its value, x); the value is read BEFORE the call
//       0x0042A0C0(node + 1, [node + 1], x);   // the value is read AFTER the previous call (`mov ecx,[esi+4]`), i.e. after anything the callee wrote
//       0x0042A0C0(node + 2, [node + 2], x);
//       node = [node + 3];                     // re-read after the third call
//   } while (node);
//   return <result of the last 0x0042A0C0 call>;    // `__stdcall` helper that writes EAX at its first instruction (`mov eax,esi` after loading its argument) on every path: full EAX
//
// Verified in the function lab (tests/lab/FUN_0042a070.cpp): the original is entered through lab::EaxThunk with a random entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042a070(void* /*self*/, uint32_t entryEax, void* node, uint32_t x) {
    if (!node) return entryEax;
    uint32_t r;
    uint8_t* p = static_cast<uint8_t*>(node);
    do {
        r = h2::callStd<uint32_t>(0x0042A0C0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), h2::rd<uint32_t>(p, 0), x);
        p += 4;
        r = h2::callStd<uint32_t>(0x0042A0C0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), h2::rd<uint32_t>(p, 0), x);
        p += 4;
        r = h2::callStd<uint32_t>(0x0042A0C0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), h2::rd<uint32_t>(p, 0), x);
        p = static_cast<uint8_t*>(h2::rdp(p, 4));
    } while (p);
    return r;
}

} // namespace h2::impl
