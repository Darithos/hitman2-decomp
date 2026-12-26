// ZWinGfxHandler vtable slot 177 -- 0x004BC350 -- create a child object through a factory and initialise it from this handler's data; returns the child (or 0).
//
//   ZGEOM* __thiscall ZWinGfxHandler_vf177(ZWinGfxHandler* this, ZGROUP* factory, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0x10; EAX = the child pointer (0 when the factory failed)
//
// child = factory->vf158(0x0068AC30, 0x0068AC3C, 0, 1)                (`mov ecx,[esp+0x14] ; mov eax,[ecx] ; call [eax+0x278]`, 4 stack args; the pushes are 1, 0, 0x68ac3c, 0x68ac30)
// if (child == 0) return 0;                                            (ESI = EAX; the null path ends in `mov eax,esi` = 0)
// child[0x8C] = this[0x80];  child[0x8C] = this[0x80];                  (the original loads and stores the same dword twice; kept)
// child[0x90] = this[0x84];  child[0x94] = this[0x88];  child[0x98] = this[0x8C];  child[0x9C] = this[0x90];  child[0xA0] = this[0x94];
// *(uint8_t*)(child + 0x8B) = 1;
// res = this->vf175(child, a1)                                         (`call [edx+0x2bc]`, 2 stack args; res is the object returned in EAX, EDI)
// res->vf146(0x2F)                                                     (`call [edx+0x248]`)
// child->vf187(a2)                                                     (`call [eax+0x2ec]`; the vtable pointer is re-read from the child before EVERY virtual call)
// child->vf82()                                                        (`call [edx+0x148]`)
// callThis(0x005BBFA0, *(void**)(child + 8), 0x800000, 0)              (ECX = [esi+8] read AFTER vf82; __thiscall, RET 8)
// child->vf83()                                                        (`call [eax+0x14c]`)
// child->vf180(1)                                                      (`call [edx+0x2d0]`)
// res->vf143(a3)                                                       (`call [eax+0x23c]`)
// return child                                                         (`mov eax,esi`)
//
// EAX AT THE RET: always ESI = the factory's result (`mov eax,esi` at the shared exit), a full register. The factory's slot 158 is 0x00440430 for every ZGROUP-derived class (38 classes), which
// returns `mov eax,[esi+0x54]` or (esi == 0) 0: a full write on all paths, so the result does not depend on the EAX (the vtable pointer) at the call. The other slot-158 targets belong to classes
// with a different signature (camera, player, ...) that cannot be a legitimate receiver of this 4-argument call; no entryEax / thunk needed.
// Verified in the function lab (tests/lab/ZWinGfxHandler_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWinGfxHandler_vf177(void* self, void* /*edx*/, void* factory, uint32_t a1, uint32_t a2, uint32_t a3) {
    void* const child = h2::vcall<void*>(factory, 158, 0x0068AC30u, 0x0068AC3Cu, 0u, 1u);
    if (child != nullptr) {
        wr<uint32_t>(child, 0x8C, rd<uint32_t>(self, 0x80));
        wr<uint32_t>(child, 0x8C, rd<uint32_t>(self, 0x80));
        wr<uint32_t>(child, 0x90, rd<uint32_t>(self, 0x84));
        wr<uint32_t>(child, 0x94, rd<uint32_t>(self, 0x88));
        wr<uint32_t>(child, 0x98, rd<uint32_t>(self, 0x8C));
        wr<uint32_t>(child, 0x9C, rd<uint32_t>(self, 0x90));
        wr<uint32_t>(child, 0xA0, rd<uint32_t>(self, 0x94));
        wr<uint8_t>(child, 0x8B, 1u);
        void* const res = h2::vcall<void*>(self, 175, child, a1);
        h2::vcall<uint32_t>(res, 146, 0x2Fu);
        h2::vcall<uint32_t>(child, 187, a2);
        h2::vcall<uint32_t>(child, 82);
        h2::callThis<uint32_t>(0x005BBFA0, rdp(child, 8), 0x00800000u, 0u);
        h2::vcall<uint32_t>(child, 83);
        h2::vcall<uint32_t>(child, 180, 1u);
        h2::vcall<uint32_t>(res, 143, a3);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child));
}

} // namespace h2::impl
