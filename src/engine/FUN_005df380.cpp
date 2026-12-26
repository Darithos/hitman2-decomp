// FUN_005df380 -- 0x005DF380 -- constructor of a string-like member (callers 0x005DF277 in addMethod, FUN_005e4de0, FUN_005e5080, FUN_005e5290): allocate an 8-byte buffer, make it an empty string
// (begin = end = buf, capacity end = buf + 8, buf[0] = 0).
//
//   void* __thiscall FUN_005df380(void* this, uint32_t unused);   // RET 4 (one stack argument, never read); EAX = this
//
//   this->[0] = this->[4] = this->[8] = 0 ;
//   p = 0x005C9380(8) ;                          // __stdcall, RET 4, ECX not read (the script VM's allocator)
//   this->[0] = p ; this->[4] = p ; this->[8] = p + 8 ;
//   *(uint8_t*)p = 0 ;
//   return this ;                                // `mov eax,esi`: a full write
//
// The three zero stores happen BEFORE the allocator call (a mock sees them). A null allocation result would fault at `mov byte [eax],0` (page 0): not driven in the lab.
// Verified in the function lab (tests/lab/FUN_005df380.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df380(void* self, void* /*edx*/, uint32_t /*unused*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    const uint32_t p = h2::callStd<uint32_t>(0x005C9380, 8u);
    h2::wr<uint32_t>(self, 0, p);
    h2::wr<uint32_t>(self, 4, p);
    h2::wr<uint32_t>(self, 8, p + 8u);
    h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
