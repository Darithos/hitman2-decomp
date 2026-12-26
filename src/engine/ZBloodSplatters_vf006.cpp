// ZBloodSplatters vtable slot 6 -- 0x0044D7B0 -- log a message through the object embedded in the engine object, then forward the argument to 0x0044C110 (AL result normalised to 0/1).
//
//   uint32_t __thiscall ZBloodSplatters_vf006(ZBloodSplatters* this, uint32_t arg);        // RET 4; EAX = (0x0044C110 EAX & 0xFFFFFF00) | (its AL != 0)
//
// eng = [0x006A8C64]->0x98;                                  // g_pSysInterface (global POINTER, used unchecked); read twice: once per call below, like the original
// log = 0x00422270(eng);                                     // __thiscall, plain RET: `lea eax,[ecx+0x1C4B]` -> the object embedded in eng (the original keeps it in EDI)
// vt  = log->vtable;                                         // read BEFORE the next call (EBX = [EDI])
// id  = 0x00424310(eng2 /*[0x006A8C64]->0x98 again*/, this); // __thiscall, 1 stack arg (RET 4; `mov ecx,[ecx+4]; jmp 0x004283E0`)
// vt[24](log, 0x00685B14 /*address of a global (a string)*/, id, 4);   // vtable +0x60, 3 stack args (the `push 4` is hoisted above the 0x00424310 call); result ignored
// r = 0x0044C110(this, arg);                                 // __thiscall, 1 stack arg (RET 4)
// test al,al ; setnz al ; ret 4                              -> only AL is written: EAX bits 8..31 stay whatever 0x0044C110 left in them.
// Callee-EAX: the returned EAX is 0x0044C110's EAX with AL normalised (same shape as ZBulletMarks_vf006); the audit finds 0x0044C110 non-leaky (it writes the full EAX on every path), so a plain call is exact.
// Returned as a full uint32_t on purpose (a bool would put compiler junk in bits 8..31); the lab compares all 32 bits.
// Global read: 0x006A8C64 (pointer, two reads). Address-of: 0x00685B14. Verified in the function lab (tests/lab/ZBloodSplatters_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSplatters_vf006(void* self, void* /*edx*/, uint32_t arg) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const log = h2::callThis<void*>(0x00422270, eng);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(log, 0);
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, eng2, self);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    reinterpret_cast<uint32_t(__thiscall*)(void*, void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(log, h2::gaddr(0x00685B14), id, 4u);
    const uint32_t r = h2::callThis<uint32_t>(0x0044C110, self, arg);
    return (r & 0xFFFFFF00u) | (((r & 0xFFu) != 0u) ? 1u : 0u);
}

} // namespace h2::impl
