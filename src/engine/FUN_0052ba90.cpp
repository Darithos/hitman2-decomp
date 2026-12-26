// FUN_0052ba90 -- 0x0052BA90 -- constructor of the guide-move class of zhitman2movements.cpp (caller 0x005212B1 in CreateMovements): run the base constructor 0x005292B0 (FUN_005292b0, __thiscall,
// two stack arguments (a1, a2), RET 8, returns this), clear the bytes this+0x828 / +0x829 and the dwords this+0x82B / +0x82F / +0x833, store the vtable 0x00659858, the floats 0x43C80000 (400.0)
// at +0x81C, 0x441D8000 (630.0) at +0x820, 0x3E8590B2 at +0x824, then clear the dwords this+0x843 / +0x83F / +0x83B and return this.
//
//   uint32_t __thiscall FUN_0052ba90(void* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = this (`mov eax,esi`, nothing writes EAX afterwards)
//
// The base constructor's result is ignored (EAX is reloaded from ESI at the end): no callee-EAX dependence. The writes after the call are kept in the original's order (byte, byte, dword x3,
// vtable, three floats, dword x3). Verified in the function lab (tests/lab/FUN_0052ba90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0052ba90(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x005292B0, self, a1, a2);
    h2::wr<uint8_t>(self, 0x828, 0);
    h2::wr<uint8_t>(self, 0x829, 0);
    h2::wr<uint32_t>(self, 0x82B, 0);
    h2::wr<uint32_t>(self, 0x82F, 0);
    h2::wr<uint32_t>(self, 0x833, 0);
    h2::wr<uint32_t>(self, 0, 0x00659858u);
    h2::wr<uint32_t>(self, 0x81C, 0x43C80000u);
    h2::wr<uint32_t>(self, 0x820, 0x441D8000u);
    h2::wr<uint32_t>(self, 0x824, 0x3E8590B2u);
    h2::wr<uint32_t>(self, 0x843, 0);
    h2::wr<uint32_t>(self, 0x83F, 0);
    h2::wr<uint32_t>(self, 0x83B, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
