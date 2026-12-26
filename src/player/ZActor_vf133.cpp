// ZActor vtable slot 133 -- 0x004664C0 -- forward to the base method 0x0047EE20; first, when this+0x66F is set and the argument object has flag 0x40 in byte +0x7C, run a short switch-off sequence.
//
//   uint32_t __thiscall ZActor_vf133(ZActor* this, void* obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);        // RET 0x14; EAX = 0 for obj == null, else the 0x0047EE20 result
//
// if (obj == 0) return 0;                                                       // (nothing else is touched)
// if (this->0x66F != 0 && (obj->0x7C & 0x40) != 0) {
//     this.vf9();  this.vf366(1);  this->0x66F = 0 (byte);  this.vf367();       // the byte is cleared AFTER vf366 and BEFORE vf367
// }
// return callThis(0x0047EE20, this, obj, a2, a3, a4, a5);                       // EAX = its result
// Verified in the function lab (tests/lab/ZActor_vf133.cpp), direct call 0x0047EE20 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf133(void* self, void* /*edx*/, void* obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    if (obj == nullptr) return 0u;
    if (rd<uint8_t>(self, 0x66F) != 0 && (rd<uint8_t>(obj, 0x7C) & 0x40u) != 0) {
        h2::vcall<void>(self, 9);
        h2::vcall<void>(self, 366, 1u);
        wr<uint8_t>(self, 0x66F, 0);
        h2::vcall<void>(self, 367);
    }
    return h2::callThis<uint32_t>(0x0047EE20, self, obj, a2, a3, a4, a5);
}

} // namespace h2::impl
