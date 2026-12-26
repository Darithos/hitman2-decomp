// ZEngineDataBase_RegisterZDefine -- 0x00418C50 -- empty stub (a bare RET 0xC); touches nothing.
//
//   uint32_t __thiscall ZEngineDataBase_RegisterZDefine(ZEngineDataBase* this, uint32_t, uint32_t, uint32_t);   // RET 0xC (3 stack arguments popped, never read); EAX is never written
//
// EAX is never written: returns the CALLER's EAX on entry (`entryEax`).
// Verified in the function lab (tests/lab/ZEngineDataBase_RegisterZDefine.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_RegisterZDefine(void* /*self*/, uint32_t entryEax, uint32_t /*a0*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    return entryEax;
}

} // namespace h2::impl
