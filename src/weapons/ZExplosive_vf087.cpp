// ZExplosive vtable slot 87 -- 0x005046D0 -- set a property by id (script/message "set value"): one of the explosive's own ids, else the base class handler (a tail call).
//
//   uint32_t __thiscall ZExplosive_vf087(ZExplosive* this, uint32_t id, int32_t value);     // RET 8; EAX = 0 on the own-id paths, else the tail callee's EAX
//
// The id is compared as a 16-bit value (CMP AX,word [ecx+off]: only the low word of the first argument matters), in this order:
//   id == word[+0x4E]: byte[+0x1D] = 1                      return 0
//   id == word[+0x3E]: byte[+0x18] = 1                      return 0
//   id == word[+0x4A]: float[+0x22] = (float)value          return 0     (FILD dword + FSTP float: signed 32-bit int rounded to float)
//   id == word[+0x4C]: float[+0x1E] = (float)value          return 0
//   id == word[+0x50]: float[+0x2A] = (float)value          return 0
//   id == word[+0x52]: callThis(0x00504C50, this)           return 0     (__thiscall, no stack argument, result ignored: `xor eax,eax` follows)
//   otherwise: `mov [esp+4],eax` (EAX = id as loaded = the same dword) and `jmp 0x0043E7D0` with ECX = this untouched: TAIL CALL, 2 stack arguments (the callee's RET 8): its EAX (0) is ours.
// All own-id paths set the full EAX (`xor eax,eax`), so uint32_t 0. The tail callee 0x0043E7D0 ends in `xor eax,eax; ret 8` (full EAX), so no entryEax is needed.
// Verified in the function lab (tests/lab/ZExplosive_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZExplosive_vf087(void* self, void* /*edx*/, uint32_t id, uint32_t value) {
    const uint16_t w = static_cast<uint16_t>(id);
    if (w == rd<uint16_t>(self, 0x4E)) {
        wr<uint8_t>(self, 0x1D, 1);
        return 0u;
    }
    if (w == rd<uint16_t>(self, 0x3E)) {
        wr<uint8_t>(self, 0x18, 1);
        return 0u;
    }
    if (w == rd<uint16_t>(self, 0x4A)) {
        wr<float>(self, 0x22, static_cast<float>(static_cast<int32_t>(value)));
        return 0u;
    }
    if (w == rd<uint16_t>(self, 0x4C)) {
        wr<float>(self, 0x1E, static_cast<float>(static_cast<int32_t>(value)));
        return 0u;
    }
    if (w == rd<uint16_t>(self, 0x50)) {
        wr<float>(self, 0x2A, static_cast<float>(static_cast<int32_t>(value)));
        return 0u;
    }
    if (w == rd<uint16_t>(self, 0x52)) {
        h2::callThis<uint32_t>(0x00504C50, self);
        return 0u;
    }
    return h2::callThis<uint32_t>(0x0043E7D0, self, id, value);
}

} // namespace h2::impl
