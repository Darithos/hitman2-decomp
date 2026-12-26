// CEndCredits_ReadInput -- 0x00551110 -- optionsmenu.cpp: CEndCredits::ReadInput(DBREAD&). Walks the child geoms of the window at this+0x6E, remembers the
// ZScrollArea child (this+0xA2) and the class-0x200038 child (this+0xA6), sets the scroll area up (unless the engine is loading), clears this+0x9E and
// registers a message whose id is stored in the word this+0x9C.
//
//   uint32_t __thiscall CEndCredits_ReadInput(void* this, void* stream);     // RET 4; the stream argument is never read
//
//   [this+0xA2] = 0; [this+0xA6] = 0;
//   node = [[this+0x6E]+8];
//   while (node) {
//       if (0x005BDB40(node, 0x10003B)) {                // ZBaseGeom::IsDerivedFrom(ZScrollArea), __thiscall RET 4, AL tested
//           [this+0xA2] = [node+0x54];
//           if (!0x0041CBC0(eng)) {                      // ZEngineDataBase::IsLoading, __thiscall RET 0, AL tested; eng = [[0x006A8C64]+0x98]
//               [this+0xA2]->vf48(1);                    // [vt+0xC0]  RET 4
//               [this+0xA2]->vf212(0, 1);                // [vt+0x350] RET 8   (push 1 ; push 0)
//               [this+0xA2]->vf218(10000);               // [vt+0x368] RET 4
//           }
//       } else if (0x005BDB40(node, 0x200038)) [this+0xA6] = [node+0x54];
//       [this+0x6E]->vf21(&node);                         // [vt+0x54] RET 4: GetNext, writes the next child (or 0) into the local
//   }
//   [this+0x9E] = 0;                                      // the original's `if (&this->x != &local) this->x = local` (a smart-ref assignment from a zero local):
//                                                         // the addresses never coincide (object vs stack), so the store always runs
//   word [this+0x9C] = 0x004206E0(eng, 0x00692DB4, 0, 0x00692D2C, 0x4B8);   // RegisterZMsg, __thiscall RET 16
//   return that call's EAX;
//
// Receiver classes (rule (m)): the vf48/vf212/vf218 receiver is the child's object [node+0x54] of a geom that IsDerivedFrom(0x10003B) accepted; 0x10003B is
// the class id of ZScrollArea (data/vtables_raw.json, vtable 0x00651640), which has no subclasses: slot 48 = 0x004C20B0 (RET 4), slot 212 = 0x004C1B70
// (RET 8), slot 218 = 0x004C2830 (RET 4): the pushes before each call are popped by that call (the census's ZScrollbar/ZSlider and CHM2ButtonCustom/
// ZScrollArea disagreement is over sibling classes that cannot reach the site). vf21 on [this+0x6E] (a window/group of unknown class) pops 1 (the
// original's own ESP-relative frame needs it).
// EAX at the RET: the result of 0x004206E0 (it ends in `mov ax,bx`: bits 16..31 are its own internal EAX, the real callee runs in the game).
// Not naked: no EAX/EDX/x87 subtleties. Verified in the function lab (tests/lab/CEndCredits_ReadInput.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CEndCredits_ReadInput(void* self, void* /*edx*/, void* /*stream*/) {
    h2::wr<uint32_t>(self, 0xA2, 0u);
    h2::wr<uint32_t>(self, 0xA6, 0u);
    void* node = h2::rdp(h2::rdp(self, 0x6E), 0x8);
    while (node != nullptr) {
        if ((h2::callThis<uint32_t>(0x005BDB40, node, 0x0010003Bu) & 0xFFu) != 0) {
            h2::wr<uint32_t>(self, 0xA2, h2::rd<uint32_t>(node, 0x54));
            if ((h2::callThis<uint32_t>(0x0041CBC0, h2::rdp(h2::gp(0x006A8C64), 0x98)) & 0xFFu) == 0) {
                h2::vcall<uint32_t>(h2::rdp(self, 0xA2), 48, 1u);
                h2::vcall<uint32_t>(h2::rdp(self, 0xA2), 212, 0u, 1u);
                h2::vcall<uint32_t>(h2::rdp(self, 0xA2), 218, 10000u);
            }
        } else if ((h2::callThis<uint32_t>(0x005BDB40, node, 0x00200038u) & 0xFFu) != 0) {
            h2::wr<uint32_t>(self, 0xA6, h2::rd<uint32_t>(node, 0x54));
        }
        h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 21, &node);
    }
    h2::wr<uint32_t>(self, 0x9E, 0u);
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, 0x00692DB4u, 0u, 0x00692D2Cu, 0x4B8u);
    h2::wr<uint16_t>(self, 0x9C, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
