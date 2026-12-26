// FUN_00417c40 -- 0x00417C40 -- sysinterfaceps2.cpp (the Wintel system interface, vtable 0x0063BEC0 stored by its constructor at 0x004166AF; this
// function is its slot 11): scene shutdown / reset: releases the five held resources through slot 76, deletes the object at +0x194C, lets the
// system interface object restart, reloads the resources through 0x00417880 and replays the pending entries of the queue at +0x1D5F.
//
//   uint32_t __thiscall FUN_00417c40(void* this);   // plain RET, no stack argument
//
//   this->vf76([this+0x18A4]); this->vf76([this+0x189C]); this->vf76([0x006A8C80]); 0x00416520() (cdecl, no argument);
//   this->vf76([0x006A8C7C]); this->vf76([this+0x18A0]);                                              (slot 76 = 0x00417C20, RET 4)
//   if ((p = [this+0x194C])) { 0x00405A20(p) (thiscall, RET 0); 0x004029D0(p) (operator delete, cdecl) }   [this+0x194C] = 0;
//   g_pSysInterface->vf4(); 0x00417880(this, this+0x189C) (thiscall, RET 4); g_pSysInterface->vf3();     (slots 4 / 3 = 0x00414020 / 0x00414010, RET 0)
//   e = [this+0x98]; [this+0x54] = 1 (byte); if (e) 0x00421C30(e) (thiscall, RET 0: its tail jump 0x00422E20 FreeSceneMemory ends in RET);
//   this->vf12() (0x00418C80, RET 0); if ((o = [this+0x1E0B])) o->vf4(); this->vf7(1) (0x00416DB0, RET 4); 0x00417DB0(this) (thiscall, RET 0);
//   0x00417880(this, this+0x18A4); 0x00417880(this, &0x006A8C80); 0x00416520(); 0x00417880(this, &0x006A8C7C); 0x00417880(this, this+0x18A0);
//   this->vf16([this+0x1E0B]) (0x004196F0, RET 4); [this+0x1E0B] = 0;
//   q = this+0x1D5F; while (q->vf5()) this->vf16(q->vf12(0));                                          (queue slots 5 / 12: class unknown, pops 0 / 1)
//
// EAX: 0 (the loop ends when q->vf5() returns 0 in full EAX: `test eax,eax ; jz`).
// Slots of this read from the stored vtable 0x0063BEC0: 76 -> +0x130, 7 -> +0x1C, 12 -> +0x30, 16 -> +0x40. g_pSysInterface's slots 3 / 4: the same
// vtable (the system interface object). Receivers of [this+0x1E0B] slot 4 and of the queue's slots 5 / 12: unknown classes (`receiver unknown slot 4/5/12`).
// Globals: 0x006A8C64 (pointer, read twice), 0x006A8C7C / 0x006A8C80 (dwords read once; their addresses passed to 0x00417880).
// Verified in the function lab (tests/lab/FUN_00417c40.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417c40(void* self, void* /*edx*/) {
    uint8_t* s = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(self, 76, h2::rd<uint32_t>(s, 0x18A4));
    h2::vcall<uint32_t>(self, 76, h2::rd<uint32_t>(s, 0x189C));
    h2::vcall<uint32_t>(self, 76, h2::g<uint32_t>(0x006A8C80));
    h2::callCdecl<uint32_t>(0x00416520);
    h2::vcall<uint32_t>(self, 76, h2::g<uint32_t>(0x006A8C7C));
    h2::vcall<uint32_t>(self, 76, h2::rd<uint32_t>(s, 0x18A0));
    void* p = h2::rdp(s, 0x194C);
    if (p) {
        h2::callThis<uint32_t>(0x00405A20, p);
        h2::callCdecl<uint32_t>(0x004029D0, p);
    }
    h2::wr<uint32_t>(s, 0x194C, 0);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 4);
    h2::callThis<uint32_t>(0x00417880, self, (void*)(s + 0x189C));
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 3);
    void* e = h2::rdp(s, 0x98);
    h2::wr<uint8_t>(s, 0x54, 1);
    if (e) h2::callThis<uint32_t>(0x00421C30, e);
    h2::vcall<uint32_t>(self, 12);
    void* o = h2::rdp(s, 0x1E0B);
    if (o) h2::vcall<uint32_t>(o, 4);
    h2::vcall<uint32_t>(self, 7, 1u);
    h2::callThis<uint32_t>(0x00417DB0, self);
    h2::callThis<uint32_t>(0x00417880, self, (void*)(s + 0x18A4));
    h2::callThis<uint32_t>(0x00417880, self, h2::gaddr(0x006A8C80));
    h2::callCdecl<uint32_t>(0x00416520);
    h2::callThis<uint32_t>(0x00417880, self, h2::gaddr(0x006A8C7C));
    h2::callThis<uint32_t>(0x00417880, self, (void*)(s + 0x18A0));
    h2::vcall<uint32_t>(self, 16, h2::rd<uint32_t>(s, 0x1E0B));
    void* q = s + 0x1D5F;
    h2::wr<uint32_t>(s, 0x1E0B, 0);
    while (h2::vcall<uint32_t>(q, 5) != 0) {
        const uint32_t v = h2::vcall<uint32_t>(q, 12, 0u);
        h2::vcall<uint32_t>(self, 16, v);
    }
    return 0;
}

} // namespace h2::impl
