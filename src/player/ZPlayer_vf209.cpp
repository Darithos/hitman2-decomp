// ZPlayer vtable slot 209 -- 0x0045C180 -- "enter" half of a nesting counter: on the 0 -> 1 transition ask the scene COM for a "something" object, register a ZMsg, and clear a byte of
// the second system global; then increment the counter at this+0xB26 and set bit 0x200 of this+0x440.
//
//   uint32_t __thiscall ZPlayer_vf209(ZPlayer* this);          // plain RET; EAX = (this->+0x440 as re-read at the end) | 0x200 (mov eax,[esi+0x440]; or eax,0x200), a full write
//
// if (this->+0xB26 == 0) {
//     engine = [g_pSysInterface 0x006A8C64] + 0x98;  com = 0x00422270(engine);                     // __thiscall, RET 0: `lea eax,[ecx+0x1C4B]` (a full EAX write: the scene COM)
//     uint32_t local = 0;
//     com->vf34(0x00684994 /*address of a .data string*/, &local);                                  // [com]+0x88, __thiscall, RET 8; result ignored; the callee may set local
//     if (local != 0) {                                                                              // `edi`, read after the call
//         engine = [0x006A8C64] + 0x98;                                                              // g_pSysInterface and +0x98 are RE-READ
//         vt = [this];                                                                               // read here, kept in EBP: NOT re-read after the next call
//         r = 0x004206E0(engine, 0x00686268, 0, 0x00686234, 0x155);                                  // RegisterZMsg: __thiscall, RET 0x10 (4 stack args); EAX = r (ushort result, a full write; the audit finds it non-leaky)
//         vt[0x11C/4](this, local, r, 0);                                                            // __thiscall, RET 0xC: the fifth `push 0` of the original (pushed before the 4 arguments of
//     }                                                                                              // RegisterZMsg) is NOT popped by it; it is the third argument of this call
//     [[0x006A8C68] + 0x28] = 0 (byte);                                                              // second global pointer, read after the calls
// }
// cnt = this->+0xB26; flags = this->+0x440;  (both re-read here)  this->+0xB26 = cnt + 1;  this->+0xB10 = 0 (byte);  this->+0x440 = flags | 0x200;  return flags | 0x200;
// Callee-EAX: 0x422270 (lea, full write) and 0x4206E0 (non-leaky per tools/audit_callee_eax.py) feed registers / arguments only; the final EAX is the OR result.
// Globals: 0x006A8C64 (pointer, read twice), 0x006A8C68 (pointer, byte store). Verified in the function lab (tests/lab/ZPlayer_vf209.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf209(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0xB26) == 0) {
        void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const com = h2::callThis<void*>(0x00422270, engine);
        uint32_t local = 0;
        h2::vcall<uint32_t>(com, 0x88 / 4, h2::gaddr(0x00684994), &local);
        const uint32_t edi = *reinterpret_cast<volatile uint32_t*>(&local);
        if (edi != 0) {
            void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t vt = h2::rd<uint32_t>(self, 0);
            const uint32_t r = h2::callThis<uint32_t>(0x004206E0, engine2, h2::gaddr(0x00686268), 0u, h2::gaddr(0x00686234), 0x155u);
            const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x11C);
            reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(self, edi, r, 0u);
        }
        h2::wr<uint8_t>(h2::gp(0x006A8C68), 0x28, 0);
    }
    const uint32_t cnt = h2::rd<uint32_t>(self, 0xB26);
    const uint32_t flags = h2::rd<uint32_t>(self, 0x440);
    h2::wr<uint32_t>(self, 0xB26, cnt + 1);
    h2::wr<uint8_t>(self, 0xB10, 0);
    h2::wr<uint32_t>(self, 0x440, flags | 0x200u);
    return flags | 0x200u;
}

} // namespace h2::impl
