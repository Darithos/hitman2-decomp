// ZLNKOBJ vtable slot 173 -- 0x0047CA40 -- bind this link object to the "ground" node of a template: walk the template's node list (starting at template->0x54) until a node
// whose name equals "ground" (case-insensitive) is found, then tell this.vf171 the node's child, store the node's name at this->0x58 and call the (empty) method 0x00404C80.
//
//   uint32_t __thiscall ZLNKOBJ_vf173(ZLNKOBJ* this, ZTemplate* tmpl);               // RET 4; EAX = 1 | (bits 8..31 of the last name lookup, found path) -- see below
//
// if (!tmpl || !(*(uint32_t*)(tmpl->0xC + 0x23) & 0x100000)) { r = this.vf9(); return r & 0xFFFFFF00; }
// node = tmpl->0x54;  if (!callThis(0x4347F0, node)) return 1;
// loop: if (node) { name = callThis(0x5BDED0, node); if (!_strcmpi(name, "ground" /*0x686378*/)) goto found; }  node = callThis(0x5BB070, node);  if (callThis(0x4347F0, node)) loop;  return 1;
// found: this.vf171(node->0x54);  r = callThis(0x5BDED0, node->0x50);  callThis(0x404C80, this->0x8) /* a bare `ret` */;  this->0x58 = r;  -> return (r & 0xFFFFFF00) | 1
//
// EAX AT THE RET: every success exit ends in `mov al,1`. Exits through a 0 result of 0x4347F0 therefore return exactly 1; the found path returns the second 0x005BDED0 result with AL
// = 1, because the callee 0x00404C80 is a one-byte `ret` that leaves EAX as it got it (the order in the original is: mov ecx,[edi+8]; mov [edi+0x58],eax; call 404C80). The fail exit
// is `xor al,al` after vf9: (vf9 result & 0xFFFFFF00). Reads follow the original's order (node->0x54 before the vcall, node->0x50 after it, this->0x8 after the 0x5BDED0 call).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf173.cpp; its mock for 0x404C80 is a real pass-through of EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf173(void* self, void* /*edx*/, void* tmpl) {
    if (tmpl != nullptr) {
        const void* const flagsHolder = rdp(tmpl, 0xC);
        if ((rd<uint32_t>(flagsHolder, 0x23) & 0x100000u) != 0) {
            uint32_t node = rd<uint32_t>(tmpl, 0x54);
            if (h2::callThis<uint32_t>(0x004347F0, reinterpret_cast<void*>(static_cast<uintptr_t>(node))) == 0) return 1u;
            for (;;) {
                void* const nodep = reinterpret_cast<void*>(static_cast<uintptr_t>(node));
                if (node != 0) {
                    const char* const name = h2::callThis<const char*>(0x005BDED0, nodep);
                    if (h2::callCdecl<uint32_t>(0x00619070, name, reinterpret_cast<const char*>(static_cast<uintptr_t>(0x00686378))) == 0) {
                        h2::vcall<uint32_t>(self, 171, rd<uint32_t>(nodep, 0x54));
                        const uint32_t r = h2::callThis<uint32_t>(0x005BDED0, rdp(nodep, 0x50));
                        void* const holder = rdp(self, 0x8);
                        wr<uint32_t>(self, 0x58, r);
                        h2::callThis<uint32_t>(0x00404C80, holder);
                        return (r & 0xFFFFFF00u) | 1u;
                    }
                }
                node = h2::callThis<uint32_t>(0x005BB070, nodep);
                if (h2::callThis<uint32_t>(0x004347F0, reinterpret_cast<void*>(static_cast<uintptr_t>(node))) == 0) return 1u;
            }
        }
    }
    const uint32_t r = h2::vcall<uint32_t>(self, 9);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
