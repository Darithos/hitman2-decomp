// FUN_0040edd0 -- 0x0040EDD0 -- open (or create) a file for writing and seek to its end: returns the handle, or 0 when CreateFileA failed.
//
//   uint32_t __thiscall FUN_0040edd0(void* this /*unused*/, const char* path);     // RET 4: one stack argument; ECX is not read; vtable slot 3 of the class at 0x0063BA40 (data ref 0x0063BA4C)
//
//   h = CreateFileA(path, 0x40000000 /*GENERIC_WRITE*/, 0, 0, 4 /*OPEN_ALWAYS*/, 0x80 /*NORMAL*/, 0);        // call [0x0063B1A0], __stdcall, 7 arguments
//   if (h == 0xFFFFFFFF) return 0;
//   SetFilePointer(h, 0, 0, 2 /*FILE_END*/);                         // call [0x0063B07C], __stdcall, 4 arguments; the result is dead
//   return h;                                                        // `mov eax,esi`: ALL of EAX (the SetFilePointer result does not reach EAX)
//
// Both IAT slots are read at their calls, like the original. The lab points them at logging __stdcall mocks (the real APIs never run; see the test header).
// Verified in the function lab (tests/lab/FUN_0040edd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040edd0(void* /*ecx*/, void* /*edx*/, const char* path) {
    typedef uint32_t(__stdcall * CreateFileA_t)(const char*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * SetFilePointer_t)(uint32_t, int32_t, void*, uint32_t);
    const uint32_t h = reinterpret_cast<CreateFileA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1A0)))(path, 0x40000000u, 0u, 0u, 4u, 0x80u, 0u);
    if (h == 0xFFFFFFFFu) return 0u;
    reinterpret_cast<SetFilePointer_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B07C)))(h, 0, nullptr, 2u);
    return h;
}

} // namespace h2::impl
