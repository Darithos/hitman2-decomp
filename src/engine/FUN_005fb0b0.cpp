// FUN_005fb0b0 -- 0x005FB0B0 -- "submit a request" method of the engine-database worker object (enginedatabase.cpp): record a request (from a descriptor and three values) and signal the worker's event.
//
//   uint32_t __thiscall FUN_005fb0b0(void* this, void* a1, uint32_t a2, uint32_t a3, uint32_t a4);       // RET 0x10; EAX = a3 (the third stack argument, `mov eax,esi`)
//
//   [this+0x292] = [a1+0x37];  [this+0x29A] = a2;  [this+0x29E] = a3;  [this+0x2A2] = a4;
//   [this+0x296] = [a1+0x43] + a2;                       // the descriptor is read AFTER the three stores above (kept in that order)
//   SetEvent([this+0x286]);                              // call [0x0063B1CC]  (IAT slot of KERNEL32!SetEvent, __stdcall, 1 argument); its result is ignored
//   return a3;
// Stack arguments (from the asm: [esp+4] a1 -> EAX, [esp+8] a2 -> EDX, [esp+0xC] a3 -> ESI, [esp+0x10] a4 -> EDI after the pushes). The IAT slot is read at the call. The lab maps the exe with
// unresolved imports: the test patches the slot with a logging __stdcall mock (the real API never runs; limit in the test header).
// Verified in the function lab (tests/lab/FUN_005fb0b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb0b0(void* self, void* /*edx*/, void* a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::wr<uint32_t>(self, 0x292, h2::rd<uint32_t>(a1, 0x37));
    h2::wr<uint32_t>(self, 0x29A, a2);
    h2::wr<uint32_t>(self, 0x29E, a3);
    h2::wr<uint32_t>(self, 0x2A2, a4);
    h2::wr<uint32_t>(self, 0x296, h2::rd<uint32_t>(a1, 0x43) + a2);
    typedef uint32_t(__stdcall * SetEventFn)(uint32_t);
    reinterpret_cast<SetEventFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1CC)))(h2::rd<uint32_t>(self, 0x286));
    return a3;
}

} // namespace h2::impl
