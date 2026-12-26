// ZEngineDataBase::FreeRoutsLists -- 0x00422DC0 -- delete the 32 route-list objects at +0x44.., release the object at +0xC4, then tail-jump to 0x0041BD60 on this+0xC8.
//
//   uint32_t __thiscall ZEngineDataBase_FreeRoutsLists(ZEngineDataBase* this);     // RET; EAX = the 0x0041BD60 result (0)
//
// for (i = 0; i < 32; ++i) { p = this->0x44[i]; if (p) { p.vf0(1);  this->0x44[i] = 0; } }       -- virtual deleting destructor (slot 0, one stack arg = 1); the slot is re-read each pass
// p = this->0xC4;
// if (p) { 0x00425190(p) (__thiscall, no args);  0x004029D0(p) (__cdecl, 1 arg: the caller pops it);  this->0xC4 = 0; }
// return 0x0041BD60(this + 0xC8);               -- tail jump: __thiscall, no stack args, RET; the callee is `xor eax,eax ; mov [ecx+0xA04],eax ; mov [ecx+0xA0C],eax ; ret`: EAX = 0
//
// Verified in the function lab (tests/lab/ZEngineDataBase_FreeRoutsLists.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_FreeRoutsLists(void* self, void* /*edx*/) {
    for (unsigned i = 0; i < 32; ++i) {
        void* const p = rdp(self, 0x44 + 4 * i);
        if (p != nullptr) {
            h2::vcall<uint32_t>(p, 0, 1u);
            wr<uint32_t>(self, 0x44 + 4 * i, 0u);
        }
    }
    void* const q = rdp(self, 0xC4);
    if (q != nullptr) {
        h2::callThis<uint32_t>(0x00425190, q);
        h2::callCdecl<uint32_t>(0x004029D0, q);
        wr<uint32_t>(self, 0xC4, 0u);
    }
    return h2::callThis<uint32_t>(0x0041BD60, static_cast<uint8_t*>(self) + 0xC8);
}

} // namespace h2::impl
