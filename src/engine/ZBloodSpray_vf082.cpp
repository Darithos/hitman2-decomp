// ZBloodSpray vtable slot 82 -- 0x0042DEE0 -- log a message, then (re)initialise the four spray slots: fill the pointer tables inside the object.
//
//   uint32_t __thiscall ZBloodSpray_vf082(ZBloodSpray* this);          // plain RET; EAX = the ADDRESS OF A STACK SLOT of the original's own frame (see below)
//
// eng = [0x006A8C64]->0x98;  id0 = this->8;                          // g_pSysInterface (global POINTER, used unchecked); read twice (once before, once after the call below)
// log = 0x00422270(eng);                                             // __thiscall, plain RET: `lea eax,[ecx+0x1C4B]` -> the object embedded in eng (kept in EDI); its vtable is read BEFORE the next call
// id  = 0x00424300(eng2 /*[0x006A8C64]->0x98 again*/, id0);          // __thiscall, 1 stack arg (RET 4; `mov ecx,[ecx+4]; jmp 0x00428370`)
// log.vf24(0x00684BB4 /*address of a global (a string)*/, id, 0x10);  // vtable +0x60, 3 stack args (the `push 0x10` is hoisted above the 0x00424300 call); result ignored
// this->0x20 = this+0x28;
// for (k = 0; k < 4; ++k) {                                          // ECX = 4*k, EAX = this+0x54+0x20*k
//     this->0x20[k] = this+0x38+0x20*k;                              // [ecx + [this+0x20]] (the pointer is re-read from memory each iteration)
//     *(this+0x54+0x20*k) = this+0x118+0x120*k;  *(this+0x4C+0x20*k) = this+0x598+0x240*k;  *(this+0x50+0x20*k) = 0;
// }
// if (this+0x24 != &slot) *(this+0x24) = 0;                          // `lea eax,[esp+0x10]; cmp esi,eax; jz`: &slot is the original's saved-ECX stack slot; never equal for a real object
// return &slot;                                                      // EAX = [esp+0x10] address = entry ESP - 4 (the address of the `push ecx` slot of the original's frame)
// EAX AT THE RET is therefore a stack address (junk for every caller; nobody can use it as a valid pointer). It is reproduced as `entry ESP - 4` through _AddressOfReturnAddress() (= entry ESP:
// the address of the return address); the lab checks it relative to the entry ESP of each side (a recording thunk), see the test.
// Callee-EAX: no call result reaches EAX (EAX is overwritten by the loop and the final lea). 0x00422270 and 0x00424300 write the full EAX; their results are used as ECX / arguments only.
// Global read: 0x006A8C64 (pointer, two reads). Address-of: 0x00684BB4. Verified in the function lab (tests/lab/ZBloodSpray_vf082.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSpray_vf082(void* self, void* /*edx*/) {
    const uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress())) - 4u;   // entry ESP - 4: the `push ecx` slot of the original
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id0 = h2::rd<uint32_t>(self, 0x8);
    void* const log = h2::callThis<void*>(0x00422270, eng);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(log, 0);
    const uint32_t id = h2::callThis<uint32_t>(0x00424300, eng2, id0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    reinterpret_cast<uint32_t(__thiscall*)(void*, void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(log, h2::gaddr(0x00684BB4), id, 0x10u);

    h2::wr<uint32_t>(self, 0x20, me + 0x28u);
    for (uint32_t k = 0; k < 4; ++k) {
        void* const tbl = h2::rdp(self, 0x20);
        h2::wr<uint32_t>(tbl, k * 4u, me + 0x38u + 0x20u * k);
        h2::wr<uint32_t>(self, 0x54u + 0x20u * k, me + 0x118u + 0x120u * k);
        h2::wr<uint32_t>(self, 0x4Cu + 0x20u * k, me + 0x598u + 0x240u * k);
        h2::wr<uint32_t>(self, 0x50u + 0x20u * k, 0u);
    }
    if (me + 0x24u != slot) h2::wr<uint32_t>(self, 0x24, 0u);
    return slot;
}

} // namespace h2::impl
