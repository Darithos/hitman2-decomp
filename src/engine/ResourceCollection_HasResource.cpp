// ResourceCollection_HasResource -- 0x0042A990 -- does the collection contain a resource of this name: look the name up in the sorted table at +4 through 0x0042A870.
//
//   uint32_t __thiscall ResourceCollection_HasResource(void* this, const char* name);   // RET 4; EAX = see below
//
//   t = [this+4] ;                                      // the table
//   if (t == 0) return 0 ;                              // `xor al,al` with EAX = t = 0 loaded: EAX is exactly 0
//   r = 0x0042A870(name, t) ;                           // __thiscall (ECX = this, never read by the callee), two stack arguments (RET 8), pushed as `push t ; push name`
//   return (r & 0xFFFFFF00) | (r != 0) ;               // `test eax,eax ; setnz al ; ret 4`: setnz writes only AL, bits 8..31 are r's
//
// Callers (all `push name ; mov ecx,[[sys+0x98]+0xAE0] ; call`, then `test al,al`): SetLocaleFolder 0x0052EE1A, FillItemDetails 0x00546430 / 0x00546723, MapActionStrings 0x0056F97C, 0x0057C802.
// Callee-EAX (R1): 0x0042A870 writes all of EAX on every return path (`dec eax ; and eax,edx` / `xor eax,eax`), read from its asm, so no preload is needed. It does not read ECX (`xor ecx,ecx`
// comes before any use; the calls.txt flag is a false positive) but is called thiscall with ECX = this like the original.
// Verified in the function lab (tests/lab/ResourceCollection_HasResource.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ResourceCollection_HasResource(void* self, void* /*edx*/, const char* name) {
    const uint32_t table = h2::rd<uint32_t>(self, 4);
    if (table == 0u) return 0u;
    const uint32_t r = h2::callThis<uint32_t>(0x0042A870, self, name, table);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
