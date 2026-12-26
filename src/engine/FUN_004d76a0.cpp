// FUN_004d76a0 -- 0x004D76A0 -- projectilehit.cpp: handler of a message addressed to this object (compares the message id with the id stored at this+0x7F); when it matches and the target object
// (looked up through the engine object of the system interface) exists, optionally check a position against a second object and then run 0x004D7750. Always returns 0.
//
//   uint32_t __thiscall FUN_004d76a0(void* this, uint32_t id, void** const* pos);    // RET 8; EAX = 0 in full (`xor eax,eax`) on every path
//
//   if ((uint16)id == word[this+0x7F]) {
//       o = [g_pSysInterface+0x98]->0x00424330([this+0x73]);                         // __thiscall one argument, RET 4 (thunk to 0x00428470)
//       if (o) {
//           if (byte[this+0x72]) {
//               p = *pos;  v = { [p+0x28], [p+0x2C], [p+0x30] };                      // a 12-byte stack local (the original reserves exactly 12 bytes)
//               o2 = [g_pSysInterface+0x98]->0x00424330([this+0x77]);                // the global is read again
//               o2->slot36(&v);                                                       // +0x90, one argument
//               if (!(uint8)o2->slot91(&v, 0)) return 0;                              // +0x16C, two arguments (&v, 0); only AL is tested (`test al,al ; setnz al ; test al,al`)
//           }
//           0x004D7750(this);                                                         // plain RET thiscall
//       }
//   }
//   return 0;
//
// Convention from the asm: `mov edi,ecx` (ECX read), two stack arguments, `RET 8`. The second argument is a pointer to a pointer to a record whose floats at +0x28/+0x2C/+0x30 are copied
// (read through `[[esp+0x18]]`, after the first call). The two global reads, the `[this+0x73]` / `[this+0x77]` reads and the calls keep the original's order. EAX at the RET is always 0 (`xor eax,eax`):
// no callee's EAX reaches it (the slot results are only tested), so plain h2::vcall is enough here. Receivers of slots 36 / 91 = the object 0x00424330 returns (class unknown, both pop exactly
// the pushed arguments). Global: g_pSysInterface 0x006A8C64 (pointer, read twice).
// Size 165. Verified in the function lab (tests/lab/FUN_004d76a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d76a0(void* self, void* /*edx*/, uint32_t id, void* pos) {
    if (static_cast<uint16_t>(id) != h2::rd<uint16_t>(self, 0x7F)) return 0u;
    const uint32_t key1 = h2::rd<uint32_t>(self, 0x73);
    void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, e1, key1);
    if (o == nullptr) return 0u;
    if (h2::rd<uint8_t>(self, 0x72) != 0u) {
        void* const p = h2::rdp(pos, 0);
        uint32_t v[3];
        v[0] = h2::rd<uint32_t>(p, 0x28);
        v[1] = h2::rd<uint32_t>(p, 0x2C);
        const uint32_t key2 = h2::rd<uint32_t>(self, 0x77);
        v[2] = h2::rd<uint32_t>(p, 0x30);
        void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const o2 = h2::callThis<void*>(0x00424330, e2, key2);
        h2::vcall<uint32_t>(o2, 36, &v[0]);
        const uint32_t r = h2::vcall<uint32_t>(o2, 91, &v[0], 0u);
        if (static_cast<uint8_t>(r) == 0u) return 0u;
    }
    h2::callThis<uint32_t>(0x004D7750, self);
    return 0u;
}

} // namespace h2::impl
