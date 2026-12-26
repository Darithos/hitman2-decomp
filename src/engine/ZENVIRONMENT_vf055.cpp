// ZENVIRONMENT_vf055 -- 0x00482D40 -- empty stub (a bare RET 0x10); touches nothing.
//
//   uint32_t __thiscall ZENVIRONMENT_vf055(ZENVIRONMENT* this, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x10 (4 stack arguments popped, never read); EAX is never written
//
// EAX is never written: returns the CALLER's EAX on entry (`entryEax`).
// Verified in the function lab (tests/lab/ZENVIRONMENT_vf055.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZENVIRONMENT_vf055(void* /*self*/, uint32_t entryEax, uint32_t /*a0*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    return entryEax;
}

} // namespace h2::impl
