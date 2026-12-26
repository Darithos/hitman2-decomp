// FUN_0040ea20 -- 0x0040EA20 -- vtable stub (slot 52 of the classes with vtables 0x0063B920 / 0x0063BA40): ignores its four arguments and returns -1.
//
//   uint32_t __thiscall FUN_0040ea20(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = 0xFFFFFFFF (`or eax,-1`, all of EAX)
//
// No caller by address (data xrefs only: vtable slots 0x0063B9F0 and 0x0063BB10): called with `this` in ECX and four stack arguments that the callee pops (RET 0x10).
// Verified in the function lab (tests/lab/FUN_0040ea20.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0040ea20(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
