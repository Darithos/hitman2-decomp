// FUN_005d6250 -- 0x005D6250 -- SDL script engine string/array helper: copy the dword at [[this]] into *a1 and return a1.
//
//   uint32_t __thiscall FUN_005d6250(void* this, uint32_t* a1);    // RET 4; callers 0x005D6209 (FUN_005d6200: `lea eax,[esp+4]; push eax; mov esi,ecx; call`) and 0x005D72D1 (loadDependencies): __thiscall,
//                                                                  //   one pointer argument; the return value is not used by the callers but is returned as in the original
//   p = [this] ;  v = [p] ;  *a1 = v ;  return a1 ;                // EAX = a1 (`mov eax,[esp+4]`, all of EAX); a1 may alias the objects read (the reads happen first)
//
// Verified in the function lab (tests/lab/FUN_005d6250.cpp), full EAX compared, aliasing of a1 with this and *this driven. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6250(void* self, void* /*edx*/, uint32_t a1) {
    const void* p = h2::rdp(self, 0);                   // mov eax,[ecx]
    const uint32_t v = h2::rd<uint32_t>(p, 0);          // mov ecx,[eax]
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a1)), 0, v);   // mov eax,[esp+4] ; mov [eax],ecx
    return a1;
}

} // namespace h2::impl
