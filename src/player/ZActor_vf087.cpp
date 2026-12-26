// ZActor vtable slot 87 -- 0x00464A10 -- message handler: dispatch on the low 16 bits of the message code to a virtual method, then forward to the base handler 0x004825B0 unless vf182 says "handled".
//
//   uint32_t __thiscall ZActor_vf087(ZActor* this, uint32_t code, void* msg);          // RET 8; EAX is ALWAYS 0 (xor eax,eax on every path)
//
// c = (uint16_t)code;                                                    // the original compares DI (16 bits); the full dword is what the base handler gets
// c == 0x0401            : this.vf338();                                                           -> tail
// c == word[this+0x537]  : this.vf339();                                    return 0               (no tail)
// c == word[this+0x539]  : this.vf340();                                    return 0
// c == word[this+0x517]  : this.vf356(msg);                                 return 0
// c == word[this+0x519]  : this.vf376(msg);                                                        -> tail
// c == word[this+0x51B]  : this.vf377(msg);                                 return 0
// c == word[this+0x51D]  : a = (*(ZObj**)msg)->vf203();  b = a->vf200(0);                          -> tail
//                          if (b) { t = b->vf196();  if (t >= 4 && (t <= 6 || t == 8)) *(uint8_t*)(msg + 4) = 1; }     (a is dereferenced without a null check, as in the original)
// anything else          :                                                                          -> tail
// tail: if ((uint8_t)this.vf182() == 0) callThis(0x004825B0, this, code, msg);  return 0;           (only AL of the vf182 result is tested)
// The comparisons are done in this order (an earlier match wins even when several fields hold the same code).
// Verified in the function lab (tests/lab/ZActor_vf087.cpp), direct call 0x004825B0 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf087(void* self, void* /*edx*/, uint32_t code, void* msg) {
    const uint16_t c = static_cast<uint16_t>(code);
    if (c == 0x401) {
        h2::vcall<void>(self, 338);
    } else if (c == rd<uint16_t>(self, 0x537)) {
        h2::vcall<void>(self, 339);
        return 0u;
    } else if (c == rd<uint16_t>(self, 0x539)) {
        h2::vcall<void>(self, 340);
        return 0u;
    } else if (c == rd<uint16_t>(self, 0x517)) {
        h2::vcall<void>(self, 356, msg);
        return 0u;
    } else if (c == rd<uint16_t>(self, 0x519)) {
        h2::vcall<void>(self, 376, msg);
    } else if (c == rd<uint16_t>(self, 0x51B)) {
        h2::vcall<void>(self, 377, msg);
        return 0u;
    } else if (c == rd<uint16_t>(self, 0x51D)) {
        void* const a = h2::vcall<void*>(rdp(msg, 0), 203);
        void* const b = h2::vcall<void*>(a, 200, 0u);
        if (b != nullptr) {
            const uint32_t t = h2::vcall<uint32_t>(b, 196);
            if (t >= 4u && (t <= 6u || t == 8u)) wr<uint8_t>(msg, 4, 1);
        }
    }
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(self, 182)) == 0) h2::callThis<void>(0x004825B0, self, code, msg);
    return 0u;
}

} // namespace h2::impl
