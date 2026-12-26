// FUN_004a04d0 -- 0x004A04D0 -- (rangenotify.cpp; called by FUN_004A0540 at 004A059F) search the iterable collection `list` for the record whose two dwords are the pair
// (a, b) in either order; return the record or 0.
//
//   uint32_t __stdcall FUN_004a04d0(void* list, uint32_t a, uint32_t b);   // RET 0xC; ECX is NOT read (the caller sets it, the function ignores it): written as __fastcall(ecx, edx, ...)
//
//   if (list == 0) return 0;
//   list.vf18(&it);                              // call [eax+0x48]  (0x48/4 = 18), one stack arg = a 12-byte local iterator, result ignored
//   for (r = list.vf21(&it); r != 0; r = list.vf21(&it))     // call [edx+0x54] (21), one stack arg = &it, the vtable is re-read before every call
//       if (r[0] == a) { if (r[1] == b) return r; }          // first == arg2 -> second must be arg3
//       else if (r[0] == b) { if (r[1] == a) return r; }     // first == arg3 -> second must be arg2
//   return 0;
//
// EAX AT THE RET: 0 (xor eax,eax) or the record = the vf21 result in full. vf21's receiver class is unknown (the collection of another class: same iterator shape as
// CCutSequenceList_FindDuplicateObject), so the slot call goes through a naked preload thunk (EAX = &it at the call, like the original's `lea eax,[esp+0xc]`).
// Virtual slots 18 and 21: the code is esp-relative and re-pushes its single argument in a loop, so it only balances when each call pops exactly its one argument
// (`receiver unknown slot 18 / 21`, both pop 1 here; no leftover push is relied on, rule (m) not applied). Slot numbers: no constructor in scope stores the vtable.
// Verified in the function lab (tests/lab/FUN_004a04d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,list ; mov eax,it ; mov edx,[ecx] ; push eax ; call [edx+0x54]    (EAX = &it at the call)
__declspec(naked) uint32_t __stdcall F4A04D0_Call21(void* /*list*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0x54]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004a04d0(void* /*ecx*/, void* /*edx*/, void* list, uint32_t a, uint32_t b) {
    if (list == nullptr) return 0u;
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(it));
    uint32_t r = F4A04D0_Call21(list, it);
    while (r != 0u) {
        void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(r));
        const uint32_t first = h2::rd<uint32_t>(rec, 0);
        if (first == a) {
            if (h2::rd<uint32_t>(rec, 4) == b) return r;
        } else if (first == b) {
            if (h2::rd<uint32_t>(rec, 4) == a) return r;
        }
        r = F4A04D0_Call21(list, it);
    }
    return 0u;
}

} // namespace h2::impl
