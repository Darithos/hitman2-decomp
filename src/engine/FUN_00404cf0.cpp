// FUN_00404cf0 -- 0x00404CF0 -- configreader.cpp: a virtual method (the census found its address in the dwords 0x0063B5FC and 0x0063B67C, slot 19 of the
// tables that start at 0x0063B5B0 / 0x0063B630; no direct caller): looks a key up in the embedded container at this+0xAC (its own vtable, slot 27 +0x6C:
// find(key), one argument); when found, returns the value through 0x005B3060 (`mov eax,[ecx] ; ret` on the entry's [+4]); otherwise asks the system
// interface (g_pSysInterface 0x006A8C64, slot 20 +0x50: (key, &slot)) with the ADDRESS of this function's own argument slot and returns that slot as it is
// afterwards (the callee may overwrite it: a default value in, the configured value out).
//
//   uint32_t __thiscall FUN_00404cf0(void* this, uint32_t key);    // RET 4
//
//   r = (this+0xAC)->vtable[27](key);                              // receiver: the embedded object at this+0xAC (class not known from the code)
//   if (r) return FUN_005b3060([r+4]);                             // thiscall, no stack argument; writes all of EAX
//   g_pSysInterface->vtable[20](key, &key);  return key;           // re-read after the call (`mov eax,[esp+8]`)
//
// Pop counts from the original's frame: after `call [eax+0x6C]` nothing adjusts ESP and the path ends `pop esi ; ret 4` -> the slot pops its one argument;
// after `call [edx+0x50]` the original reads its argument slot as [esp+8] (only right when the callee popped both pushed dwords) and ends `pop esi ; ret 4`
// -> the slot pops 8. EAX: the getter's full result, or the argument slot's dword. Writes nothing itself; its argument slot is written by the callee
// (thiscall, callee-pop: the caller's slot). `&key` is the real argument slot (a plain uint32_t parameter gets no /GS shadow copy; checked in the listing).
// Convention from the bytes: ECX read first (`mov eax,[ecx+0xAC]`), `ret 4`. Global 0x006A8C64 (pointer, read once). No SEH frame, no x87.
// Verified in the function lab (tests/lab/FUN_00404cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00404cf0(void* self, void* /*edx*/, uint32_t key) {
    void* const sub = static_cast<uint8_t*>(self) + 0xAC;
    void* const r = h2::vcall<void*>(sub, 27, key);
    if (r) return h2::callThis<uint32_t>(0x005B3060, h2::rdp(r, 4));
    void* const sys = h2::gp(0x006A8C64);
    h2::vcall<uint32_t>(sys, 20, key, &key);
    return key;
}

} // namespace h2::impl
