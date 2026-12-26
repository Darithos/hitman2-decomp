// ZWindElement_Load -- 0x004B13E0 -- (vtable slot at 0x0064E86C, no direct caller) clear bit 6 of the flag dword at this+8, read a geometry reference from the load stream, turn it into a pointer and store it at this+0x72.
//
//   uint32_t __thiscall ZWindElement_Load(void* this, void* stream);   // RET 4; EAX = (p & 0xFFFFFF00) | 1, p = the GeomRefToPtr result (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;
//   0x0042BDE0(stream, &slot);    // ZLoadGame::operator>>(int*): __thiscall, ONE stack argument (RET 4), reads 4 bytes into *&slot. The original passes the address of its OWN stack argument
//                                 // slot (`lea eax,[esp+8]`, the slot that held `stream`): the callee overwrites it, and `mov ecx,[esp+8]` re-reads the value afterwards.
//   e = [[0x006A8C64] + 0x98];    // g_pSysInterface (global POINTER, read unchecked) -> the engine object
//   p = 0x00424330(e, slot);      // GeomRefToPtr: __thiscall, ONE stack argument (`mov ecx,[ecx+4] ; jmp 0x00428470`, RET 4 on every path), writes all of EAX
//   [this+0x72] = p;  [this+0x76] = 0;
//   return (p & 0xFFFFFF00) | 1;
//
// R2: the 4-byte out slot is a volatile local seeded with the stream pointer (the original's slot holds it until the callee writes). The slot is read back once, after the call; the global is
// read after the call too (`mov edx,[0x6A8C64]` comes after `call 0x42BDE0`). No direct caller (vtable slot only): the convention comes from the asm (`mov ecx,[esp+8]` after one push, `ret 4`).
// Verified in the function lab (tests/lab/ZWindElement_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWindElement_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    volatile uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uint32_t*>(const_cast<uint32_t*>(&slot)));
    const uint32_t ref = slot;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t p = h2::callThis<uint32_t>(0x00424330, engine, ref);
    h2::wr<uint32_t>(self, 0x72, p);
    h2::wr<uint32_t>(self, 0x76, 0u);
    return (p & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
