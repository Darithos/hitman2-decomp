// FUN_00415c30 -- 0x00415C30 -- configuration (cconfiguration.cpp): file name part of a module's path.
//
//   const char* FUN_00415c30(HMODULE h /*ECX*/);        // ECX input, plain RET, no stack argument (caller 0x00415C70: `call 0x00415C00 ; mov ecx,eax ; jmp 0x00415C30`)
//
//   if (h == 0) return (const char*)0x00683B2C;          // address of a .data string
//   GetModuleFileNameA(h, buf, 1000);                    // call [0x0063B194] = IAT slot of KERNEL32!GetModuleFileNameA (__stdcall, 3 arguments); buf = the global 0x006A5D08; result ignored
//   p = strrchr(buf, '\\');                              // 0x005A0E90 _strrchr, __cdecl (`add esp,8` after the call); it ignores ECX (`or ecx,-1` first)
//   return p ? p + 1 : buf;
// EAX = the address returned (all 32 bits on every path).
// The lab maps the exe with unresolved imports: the test points the IAT dword at a logging __stdcall mock that writes the buffer, and restores it (the real API never runs).
// Verified in the function lab (tests/lab/FUN_00415c30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00415c30(void* module, void* /*edx*/) {
    typedef uint32_t(__stdcall * GetModuleFileNameFn)(void*, void*, uint32_t);
    if (module == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00683B2C)));
    reinterpret_cast<GetModuleFileNameFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B194)))(module, h2::gaddr(0x006A5D08), 0x3E8u);
    const uint32_t p = h2::callCdecl<uint32_t>(0x005A0E90, h2::gaddr(0x006A5D08), 0x5Cu);
    if (p != 0) return p + 1;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006A5D08)));
}

} // namespace h2::impl
