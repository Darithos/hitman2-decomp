// FUN_0040f0a0 -- 0x0040F0A0 -- zgroup.cpp helper: create/open a file for writing; on failure format the system error message into a 256-byte local buffer (the text is never used).
//
//   uint32_t __stdcall FUN_0040f0a0(const char* name);   // RET 4, ECX never read (a __stdcall free function: __fastcall(ecx, edx, name) form)
//
//   h = CreateFileA(name, GENERIC_WRITE (0x40000000), 0, NULL, CREATE_ALWAYS (2), FILE_ATTRIBUTE_NORMAL (0x80), NULL);   // call [0x0063B1A0] (IAT KERNEL32!CreateFileA), 7 stack arguments, stdcall
//   if (h != -1) return h;                                           // EAX = the handle in full
//   err = GetLastError();                                            // call [0x0063B190]
//   FormatMessageA(0x1000 (FORMAT_MESSAGE_FROM_SYSTEM), 0, err, 0, buf, 0x100, 0);   // call [0x0063B058], 7 stack arguments; buf = the local 0x100-byte frame (`sub esp,0x100`, R2: sized from the original)
//   return 0;                                                        // `xor eax,eax`
//
// Each IAT slot is read at its call (`call dword ptr [slot]`) as in the original. Imports: the lab patches the three IAT dwords with __stdcall mocks (the real APIs never run; no file is opened).
// Verified in the function lab (tests/lab/FUN_0040f0a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f0a0(void* /*ecx*/, void* /*edx*/, const char* name) {
    typedef uint32_t(__stdcall * CreateFileFn)(const char*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * GetLastErrorFn)();
    typedef uint32_t(__stdcall * FormatMessageFn)(uint32_t, uint32_t, uint32_t, uint32_t, void*, uint32_t, uint32_t);
    uint8_t buf[0x100];                                                 // `sub esp,0x100`: the whole frame is the callee's buffer
    const uint32_t h = reinterpret_cast<CreateFileFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1A0)))(name, 0x40000000u, 0u, 0u, 2u, 0x80u, 0u);
    if (h == 0xFFFFFFFFu) {
        const uint32_t err = reinterpret_cast<GetLastErrorFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B190)))();
        reinterpret_cast<FormatMessageFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B058)))(0x1000u, 0u, err, 0u, buf, 0x100u, 0u);
        return 0u;
    }
    return h;
}

} // namespace h2::impl
