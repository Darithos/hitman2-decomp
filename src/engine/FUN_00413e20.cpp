// FUN_00413e20 -- 0x00413E20 -- slot 64 of the vtable at 0x0063BD78 (0x0063BE78): returns this.
//
//   void* __thiscall FUN_00413e20(void* this);          // RET (no stack argument); EAX = this (MOV EAX,ECX; full EAX)
//
// Also referenced as data from SaveBoundTrees (0x00456574) and LoadBoundTrees (0x0045677A). The receiver is never dereferenced.
// Verified in the function lab (tests/lab/FUN_00413e20.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00413e20(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
