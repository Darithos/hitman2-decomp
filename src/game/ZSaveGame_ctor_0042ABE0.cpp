// ZSaveGame constructor -- 0x0042ABE0 -- a save-stream object over the memory range [buf, buf+size).
//
//   ZSaveGame* __thiscall ZSaveGame_ctor_0042ABE0(ZSaveGame* this, char* buf, uint32_t size);   // RET 8; EAX = this
//
//   [0x00] = 0x0063B6C4 (vtable);  [0x20] = 0;  [0x08] = 0;
//   callThis(0x0042AD60, this, -1, -1);                      // SetBufferRange(this, -1, -1)   (RET 8, result ignored)
//   p = callCdecl(0x004DFA10, 0x10);                         // allocator, 1 stack argument (add esp,4)
//   r = p ? callThis(0x005B0570, p, buf, buf + size, 0x100) : 0;     // a 0x10-byte helper object's constructor (RET 12); its RESULT (EAX = the object) is what is stored
//   [0x18] = buf;  [0x04] = r;  [0x1C] = size;                // in this order, after the calls
//   return this;
// 0x005B0570 ends in `mov eax,esi` on its only `ret 0xC`, so the stored value equals p in the real game; the lab mock returns a random value to prove the CALL RESULT is stored.
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZSaveGame_ctor_0042ABE0.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_ctor_0042ABE0(void* self, void* /*edx*/, uint32_t buf, uint32_t size) {
    wr<uint32_t>(self, 0x00, 0x0063B6C4u);
    wr<uint32_t>(self, 0x20, 0u);
    wr<uint32_t>(self, 0x08, 0u);
    h2::callThis<uint32_t>(0x0042AD60, self, 0xFFFFFFFFu, 0xFFFFFFFFu);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x10u);
    uint32_t r = 0u;
    if (p != 0u) r = h2::callThis<uint32_t>(0x005B0570, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), buf, buf + size, 0x100u);
    wr<uint32_t>(self, 0x18, buf);
    wr<uint32_t>(self, 0x04, r);
    wr<uint32_t>(self, 0x1C, size);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
