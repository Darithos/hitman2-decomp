// FUN_00412380 -- 0x00412380 -- restore two Windows accessibility/keyboard system parameters that the object saved, through SystemParametersInfoA (IAT slot 0x0063B244):
//   if (this[0x36]) { SystemParametersInfoA(0x3B, 8, this+0x2E, 0); this[0x36] = 0; }
//   if (this[0x3B]) { SystemParametersInfoA(0x0B, *(dword*)(this+0x37), 0, 0); this[0x3B] = 0; }
//
//   uint32_t __thiscall FUN_00412380(void* this);           // plain RET, no stack argument (callers 0x00411875 / 0x00411EFB (tail jmp) / 0x004118EA (tail jmp): ECX = this)
//
// EDI = [0x0063B244] (the import's address, read once before the tests); both calls are __stdcall with four pushed arguments (the API pops them).
// EAX at the ret: the original never writes EAX except through `mov al,[esi+0x3B]` and the API results, so it depends on the path:
//   [0x3B] == 0 : (EAX before) & 0xFFFFFF00, where EAX before = the first API's result if it ran, else the caller's EAX on entry (`entryEax`)
//   [0x3B] != 0 : the second API's result (full EAX; a BOOL)
// Verified in the function lab (tests/lab/FUN_00412380.cpp; the IAT slot is pointed at a mock for the test). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00412380(void* self, uint32_t entryEax) {
    typedef uint32_t(__stdcall * SpiFn)(uint32_t, uint32_t, uint32_t, uint32_t);
    uint32_t eax = entryEax;
    const uint8_t f36 = h2::rd<uint8_t>(self, 0x36);
    const SpiFn spi = reinterpret_cast<SpiFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B244)));
    if (f36 != 0) {
        eax = spi(0x3Bu, 8u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + 0x2E)), 0u);
        h2::wr<uint8_t>(self, 0x36, 0);
    }
    if (h2::rd<uint8_t>(self, 0x3B) == 0) return eax & 0xFFFFFF00u;
    const uint32_t v = h2::rd<uint32_t>(self, 0x37);
    eax = spi(0x0Bu, v, 0u, 0u);
    h2::wr<uint8_t>(self, 0x3B, 0);
    return eax;
}

} // namespace h2::impl
