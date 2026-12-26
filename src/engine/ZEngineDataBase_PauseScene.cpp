// ZEngineDataBase::PauseScene(bool) -- 0x0041D0A0 -- pause (true) / resume (false) the scene clock kept in g_pSysInterface.
//
//   uint32_t __thiscall ZEngineDataBase_PauseScene(ZEngineDataBase* this, bool pause);     // RET 4; EAX: see below (several different values)
//
// old = this->0xB9C (byte);  b = (byte)pause;                      // only the low byte of the stack argument is used
// if (old == b) return;                                            // nothing to do
// sys = [0x006A8C64];                                              // g_pSysInterface (global POINTER, used unchecked)
// if (b) { if (&this->0xB9D != sys + 0x28) this->0xB9D = *(uint32_t*)(sys + 0x28); }          // remember the clock value (the object may alias sys: then nothing is copied)
// else   { *(uint32_t*)(sys + 0x44) += this->0xB9D - *(uint32_t*)(sys + 0x28); }              // add the paused time to the offset
// this->0xB9C = b;
// EAX AT THE RET (entry-EAX): a bare `mov al,[this+0xB9C]` is the only write on the early path, so EAX = (caller EAX & 0xFFFFFF00) | old there (`entryEax`); on the other paths
//   resume  : EAX = sys (the pointer loaded by `mov eax,[0x6A8C64]`)
//   pause   : EAX = *(uint32_t*)(sys + 0x28) after the copy, or sys + 0x28 (an address) when the copy was skipped because this+0xB9D aliases it.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). The object and the sysinterface can overlap in the lab (one arena), which is what the alias path needs.
// Verified in the function lab (tests/lab/ZEngineDataBase_PauseScene.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_PauseScene(void* self, uint32_t entryEax, uint32_t pause) {
    const uint8_t old = h2::rd<uint8_t>(self, 0xB9C);
    const uint8_t b = static_cast<uint8_t>(pause);
    if (old == b) return (entryEax & 0xFFFFFF00u) | old;
    uint8_t* const sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
    uint32_t eax;
    if (b != 0) {
        uint8_t* const clock = sys + 0x28;
        uint8_t* const slot = static_cast<uint8_t*>(self) + 0xB9D;
        if (slot == clock) {
            eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(clock));
        } else {
            eax = h2::rd<uint32_t>(sys, 0x28);
            h2::wr<uint32_t>(self, 0xB9D, eax);
        }
    } else {
        eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys));
        const uint32_t d = h2::rd<uint32_t>(self, 0xB9D) - h2::rd<uint32_t>(sys, 0x28);
        h2::wr<uint32_t>(sys, 0x44, h2::rd<uint32_t>(sys, 0x44) + d);
    }
    h2::wr<uint8_t>(self, 0xB9C, b);
    return eax;
}

} // namespace h2::impl
