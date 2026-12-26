// ZHitmanActionPoison_Load -- 0x005226B0 -- ZHitmanActionPoison::Load (vtable slot at 0x00659230, no direct caller): read the action's saved state from the stream/archive object `a0`. Four fields are
// read through the stream helper 0x0042BDE0, two of them converted back to a pointer/handle (0x00424330 on the engine object, 0x0040D7D0).
//
//   void* __thiscall ZHitmanActionPoison_Load(void* this, void* a0);   // RET 4; EAX = the last 0x0042BDE0 result (it returns its own ECX = a0, `mov eax,esi`)
//
//   slot = &a0 (the ADDRESS OF THE STACK ARGUMENT: `lea eax,[esp+0xC]`; the helper reads/writes the argument slot of this very frame)
//   a0->0x42BDE0(slot);                                 // __thiscall, RET 4: serialises 4 bytes into *slot
//   this[+8]   = 0x00424330([[g_pSysInterface 0x006A8C64]+0x98] /*ECX*/, *slot);       // __thiscall, RET 4 (jmp 0x00428470: writes EAX first); *slot RE-READ after the call
//   a0->0x42BDE0(slot);
//   this[+0xC] = 0x0040D7D0(*slot /*ECX*/);             // __thiscall, no stack argument, RET; *slot re-read; result in EAX
//   a0->0x42BDE0(&this[+0x10]);
//   return a0->0x42BDE0(&this[+0x14]);                  // EAX = the last call's EAX
//
// R2: the helper writes through the pointer, so the argument slot is a local uint32_t whose address is passed (the original passes the address of its argument slot; a 4-byte variable has the room the
// helper uses: it reads/writes 4 bytes). The lab mock writes a scripted value into every pointee. Callee-EAX: 0x0042BDE0 ends `mov eax,esi ; ret 4` (full EAX), 0x00424330 and 0x0040D7D0 write EAX on
// every path: plain calls keep their results.
// Globals: 0x006A8C64 (pointer, unchecked).
// Verified in the function lab (tests/lab/ZHitmanActionPoison_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionPoison_Load(void* self, void* /*edx*/, void* a0) {
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a0));      // the original's own argument slot (the helper rewrites it)
    h2::callThis<uint32_t>(0x0042BDE0, a0, &slot);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, eng, slot);
    h2::wr<uint32_t>(self, 0x08, r1);
    h2::callThis<uint32_t>(0x0042BDE0, a0, &slot);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(slot)));
    h2::wr<uint32_t>(self, 0x0C, r2);
    h2::callThis<uint32_t>(0x0042BDE0, a0, reinterpret_cast<uint8_t*>(self) + 0x10);
    return reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0042BDE0, a0, reinterpret_cast<uint8_t*>(self) + 0x14)));
}

} // namespace h2::impl
