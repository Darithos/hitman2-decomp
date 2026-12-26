// ZWINDOW vtable slot 178 -- 0x004C3F90 -- convert an object pointer into a geometry reference with the helper object kept at g_pSysInterface+0x98, and store it in this->0x60.
//
//   uint32_t __thiscall ZWINDOW_vf178(ZWINDOW* this, uint32_t ptr);   // RET 4; EAX = the result of 0x00424310 (GeomPtrToRef)
//
// sys = [0x006A8C64];                                        // g_pSysInterface (global POINTER, used unchecked)
// ref = 0x00424310(sys->0x98 /*ECX*/, ptr);                  // __thiscall, 1 stack arg (RET 4)
// this->0x60 = ref;
// return ref;                                                // EAX = the call's result (the store does not touch EAX)
//
// Callee-EAX: 0x00424310 = `mov ecx,[ecx+4]; jmp 0x004283E0`, which reaches 0x00428370 (RET 4). Every path there ends with EAX written from a full
// value (xor, or `mov eax,ebx` from a chain-derived value); the caller's entry EAX never reaches the result, so a plain call is exact.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZWINDOW_vf178.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_vf178(void* self, void* /*edx*/, uint32_t ptr) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, ptr);
    h2::wr<uint32_t>(self, 0x60, ref);
    return ref;
}

} // namespace h2::impl
