// ZLNKOBJ vtable slot 129 -- 0x0047E930 -- tear down: release every node of the list object at this+0x18, delete that object, free the buffer at this+0x1C and the helper at this+0x6C.
//
//   uint32_t __thiscall ZLNKOBJ_vf129(ZLNKOBJ* this);                        // RET; RETURNS the result of the last 0x004029D0 call (0 when none was made), callers read EAX
//
// list = this->+0x18.  if (list != 0):
//     it[3] (a 12-byte iterator buffer on the stack, exactly the original's 0xC-byte frame);
//     list.vf18(it);                                                         // slot 18 (0x48), RET 4: begin
//     while ((node = this->+0x18 . vf21(it)) != 0) callThis(0x0047B920, node + 4, 0);    // slot 21 (0x54), RET 4: next; 0x0047B920 is __thiscall RET 4
//     if (this->+0x18 != 0) this->+0x18 . vf0(1);                            // slot 0, RET 4: deleting destructor (the field is re-read after the loop)
//     this->+0x18 = 0;
// buf = this->+0x1C;  if (buf != 0) eax = callCdecl(0x004029D0, buf);        // cdecl (caller pops 4)
// help = this->+0x6C; if (help != 0) { callThis(0x00613390, help); eax = callCdecl(0x004029D0, help); }     // 0x00613390: __thiscall, no stack args
// this->+0x1C = this->+0x6C = 0.
// The list field is re-read (and its vtable fetched) before every virtual call, as in the original; `help` is kept in EDI across the 0x00613390 call.
// EAX AT THE RET: the original does nothing after the last 0x004029D0 call, so EAX = the result of the last 0x004029D0 call made; when neither buffer exists EAX is
// the zero loaded from this->+0x1C (EAX == 0 there).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf129.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf129(void* self, void* /*edx*/) {
    void* const list = rdp(self, 0x18);
    if (list != nullptr) {
        uint32_t it[3];                                                    // the original reserves 0xC bytes for the iterator buffer
        h2::vcall<uint32_t>(list, 18, it);
        uint32_t node = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
        while (node != 0) {
            h2::callThis<uint32_t>(0x0047B920, reinterpret_cast<const void*>(static_cast<uintptr_t>(node + 4)), 0u);
            node = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
        }
        void* const again = rdp(self, 0x18);
        if (again != nullptr) h2::vcall<uint32_t>(again, 0, 1u);
        wr<uint32_t>(self, 0x18, 0u);
    }
    uint32_t eax = rd<uint32_t>(self, 0x1C);
    if (eax != 0) eax = h2::callCdecl<uint32_t>(0x004029D0, eax);
    void* const help = rdp(self, 0x6C);
    if (help != nullptr) {
        h2::callThis<uint32_t>(0x00613390, help);
        eax = h2::callCdecl<uint32_t>(0x004029D0, help);
    }
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x6C, 0u);
    return eax;
}

} // namespace h2::impl
