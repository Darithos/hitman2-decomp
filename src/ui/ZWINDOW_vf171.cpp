// ZWINDOW::vf171 -- 0x004C4150 -- dispatch an event record: type 0x100 -> vf175(ev+8, flag), type 0x200 -> vf176(ev+8, flag), anything else -> ev with its low byte cleared.
//
//   uint32_t __thiscall ZWINDOW_vf171(ZWINDOW* this, const void* ev);                                 // RET 4; the slot's EAX, or (ev & ~0xFF)
//
// v = ev->0xC;  flagArg = (v & 0xFFFFFF00) | (v != 0);                                                 // SETNZ BL on a register that still holds v: the upper 24 bits of v travel along
// type 0x100: return this.vf175(ev->8, flagArg);   type 0x200: return this.vf176(ev->8, flagArg);   else return (uint32_t)ev & 0xFFFFFF00;
//
// EAX AT THE vcalls (partial-EAX audit 2026-10-11: NO CHANGE NEEDED, the audit hit is a false positive): the original calls vf175 / vf176 with EAX = ev->8 (`mov eax,[eax+8]`, the value
// it also pushes), a value a callee that returns without writing EAX would hand back. The only vtable in the exe that holds this function is ZWINDOW's (0x00652108) and its slot 175
// (0x004C41A0: `mov eax,[ecx] ; push 0 ; call [eax+0xC0] ; xor al,al ; ret 8`) and slot 176 (0x004C41B0: `push esi ; mov esi,ecx ; mov eax,[esi] ...`) both overwrite EAX before they
// ever read it, so the result never depends on the caller's EAX and a plain vcall returns exactly what the original does. (The static audit looked at the same slot of EVERY class,
// e.g. the bare `ret` 0x00403FE0; no object that reaches this function has such a method.) The other path (`xor al,al`) is exact: ev with its low byte cleared.
// Verified in the function lab (tests/lab/ZWINDOW_vf171.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOW_vf171(void* self, void* /*edx*/, const void* ev) {
    const uint32_t type = rd<uint32_t>(ev, 4);
    if (type != 0x100u && type != 0x200u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ev)) & 0xFFFFFF00u;
    const uint32_t v = rd<uint32_t>(ev, 0xC);
    const uint32_t a = rd<uint32_t>(ev, 0x8);
    const uint32_t flagArg = (v & 0xFFFFFF00u) | ((v != 0) ? 1u : 0u);
    return h2::vcall<uint32_t>(self, (type == 0x100u) ? 175u : 176u, a, flagArg);
}

} // namespace h2::impl
