// FUN_005b5ab0 -- 0x005B5AB0 -- iozip.cpp (module guess): slot 19 of the vtable 0x0065F418 (stored by the constructor at 0x005B6174 / 0x005B62F0; 0x0065F464 holds this
// function): 1 when the dword at +0x42E of the record passed as the argument equals 1, else 0. `this` is not used.
//
//   uint32_t __thiscall FUN_005b5ab0(void* this /*unused*/, void* rec);   // RET 4; ECX is WRITTEN first (`mov ecx,[esp+4]`), never read
//
//   return *(uint32_t*)(rec + 0x42E) == 1 ;        // `xor eax,eax ; cmp ; sete al`: all of EAX defined
// Convention from the bytes: one stack argument, RET 4, ECX not read: the __fastcall (ecx, edx, rec) form serves both a __stdcall and a __thiscall that ignores this
// (it is a vtable slot, so callers pass this in ECX; no direct caller).
// Verified in the function lab (tests/lab/FUN_005b5ab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b5ab0(void* /*ecx*/, void* /*edx*/, void* rec) {
    return h2::rd<uint32_t>(rec, 0x42E) == 1u ? 1u : 0u;
}

} // namespace h2::impl
