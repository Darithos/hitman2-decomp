// ZGROUP::vf105 -- 0x0043F9A0 -- forward to the base implementation; when it produced a result and the flag is set, notify every child of the group.
//
//   uint32_t __thiscall ZGROUP_vf105(ZGROUP* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t flag);   // RET 0x14; EAX = the base result
//
// r = 0x0043C8D0(this, a1, a2, a3, a4, 0)           (__thiscall, 5 stack args; the base implementation)
// if (low byte of flag != 0 && r != 0)
//     for (node = this->0x50; node != 0; node = node->0x60)            (the next link is re-read after each child call)
//         child = node->0x54;  if (child != 0) {
//             name = child->0x04;  if (name == 0) name = 0x00684A94 ("<NONAME>");
//             child.vf105(r, 0, name, *(uint32_t*)(child->0x0C), 1);   (virtual slot 105 = [vtable + 0x1A4]; result ignored)
//         }
// return r;                                          (EAX = r on every path: `mov eax, edi`)
//
// *(child->0x0C) is dereferenced for every child (also when the name is non-null). Only the low byte of `flag` is tested (`mov al,[esp+..]; test al,al`).
// Verified in the function lab (tests/lab/ZGROUP_vf105.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf105(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t flag) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043C8D0, self, a1, a2, a3, a4, 0u);
    if ((flag & 0xFFu) == 0 || r == 0) return r;
    for (void* node = rdp(self, 0x50); node != nullptr; node = rdp(node, 0x60)) {
        void* const child = rdp(node, 0x54);
        if (child == nullptr) continue;
        uint32_t name = rd<uint32_t>(child, 0x04);
        const uint32_t v = rd<uint32_t>(rdp(child, 0x0C), 0);
        if (name == 0u) name = 0x00684A94u;
        h2::vcall<uint32_t>(child, 105, r, 0u, name, v, 1u);
    }
    return r;
}

} // namespace h2::impl
