// ZHitmanActionStrangulate_Load -- 0x00524BF0 -- load handler of ZHitmanActionStrangulate (vtable slot, data xref 0x006592D4): read a dword into this+0x1C, read a second dword (a geom reference) and
// store the pointer 0x00424330 resolves it to in this+0xC.
//
//   uint32_t __thiscall ZHitmanActionStrangulate_Load(void* this, void* stream);   // RET 4; EAX = the result of the 0x00424330 call (all of EAX), also stored in this+0xC
//
//   0x0042BDE0(stream, &this[+0x1C]);                                // ZLoadGame::operator>>(int*): __thiscall (ECX = stream), one stack argument (RET 4); its result is dead
//   0x0042BDE0(stream, &slot);                                       // the original reads into its OWN incoming argument slot ([esp+0xC] after two pushes): a 4-byte stack dword that held `stream`
//   p = 0x00424330(engine, slot);                                    // GeomRefToPtr: engine = [[0x006A8C64]+0x98], __thiscall, one stack argument; thunk into 0x00428470 (RET 4)
//   this[+0xC] = p;   return p;
//
// The local dword is initialised with the stream pointer (what the original's slot holds before the callee overwrites it); the callee writes at most 4 bytes there (R2: the original's region is exactly the
// 4-byte argument slot). Callee-EAX: 0x00424330 -> 0x00428470 -> 0x00428400 write EAX in full on every path (xor eax,eax / mov eax,[..] / add), so the plain call result is the original's EAX.
// Global g_pSysInterface (0x006A8C64) is read once, as a pointer. No direct caller (vtable slot only): convention from the asm (`mov edi,[esp+0xc]`, `mov esi,ecx`, RET 4).
// Verified in the function lab (tests/lab/ZHitmanActionStrangulate_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHitmanActionStrangulate_Load(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x1C);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BDE0, stream, &slot);
    const uint32_t ref = slot;
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ptr = h2::callThis<uint32_t>(0x00424330, engine, ref);
    h2::wr<uint32_t>(self, 0x0C, ptr);
    return ptr;
}

} // namespace h2::impl
