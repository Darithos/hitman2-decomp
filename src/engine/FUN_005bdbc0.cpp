// FUN_005bdbc0 -- 0x005BDBC0 -- is bit 0 of the flag byte at +0x18 of the resource behind this object set? (this->0x54 -> +0x10 -> byte +0x18, bit 0)
//
//   uint32_t __thiscall FUN_005bdbc0(void* this);        // plain RET, no stack argument; EAX = 1 or 0 (the FULL EAX: `mov eax,1` / `xor eax,eax`)
//
//   a = this->0x54;  if (a == 0) return 0;  b = a->0x10;  if (b == 0) return 0;  return (*(uint8_t*)(b + 0x18) & 1) != 0;
//
// Convention from the asm (ECX read first, plain RET) and the callers (FUN_00431580 0x00431BD5, FUN_00541090 0x00541103: nothing pushed): __thiscall, no stack arguments.
// Verified in the function lab (tests/lab/FUN_005bdbc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bdbc0(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x54);
    if (a == 0u) return 0u;
    const uint32_t b = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0x10);
    if (b == 0u) return 0u;
    if ((h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(b)), 0x18) & 1u) == 0u) return 0u;
    return 1u;
}

} // namespace h2::impl
