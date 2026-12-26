// FUN_005ade30 -- 0x005ADE30 -- look up an export of the module at this+8: GetProcAddress(this->hModule, name) (timeslicing.h).
//
//   uint32_t __thiscall FUN_005ade30(void* this, const char* name);      // RET 4
//
//   h = this[8] ; if (h == 0) return 0 ;                                  // EAX = h = 0
//   return GetProcAddress(h, name) ;                                      // `call [0x0063B088]` (IAT slot, __stdcall, 2 arguments), EAX = the API's
// Verified in the function lab (tests/lab/FUN_005ade30.cpp: the IAT dword is patched with a logging __stdcall mock; the real API never runs). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ade30(void* self, void* /*edx*/, const void* name) {
    typedef uint32_t(__stdcall * Api)(uint32_t, const void*);
    const uint32_t h = h2::rd<uint32_t>(self, 8);
    if (h == 0) return h;
    return reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B088)))(h, name);
}

} // namespace h2::impl
