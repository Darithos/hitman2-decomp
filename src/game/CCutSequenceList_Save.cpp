// CCutSequenceList_Save -- 0x00493670 -- cutsequence.cpp (engine/eventsbase): CCutSequenceList::Save(ZSaveGame*), RET 4. Virtual: slot 2 of the vtable 0x0064BD88
// (stored by the constructors at 0x004901CA / 0x004902AE).
//
//   uint32_t __thiscall CCutSequenceList_Save(void* this, ZSaveGame* sg);       // ECX = this
//
// this[8] &= ~0x40; then into sg (all thiscall RET 4 on sg, each returns sg): 0x0042BDC0 (dword) of this[0x9E], [0xA2], [0xA6], [0xAA], [0xAE], [0xB2], [0xB6];
// 0x0042BE00 (byte, pushed zero-extended) of this[0xC7], [0xC8], [0xC9], [0xCA], [0xC2], [0xC3], [0xC4], [0xC5]; 0x0042BDC0 of this[0x104] (a TIMETYPE by value: the
// original reserves the slot with `push ecx` and stores into it, the same dword on the stack), [0x108], [0x10C], [0x118];
// sg->vf4(this[0xBA], this[0x118]) and sg->vf4(this[0xBE], this[0x118]) (+0x10, RET 8: the raw-bytes writer, as 0x0042BDC0 itself calls it with (ptr, 4));
// n = number of entries of the list embedded at this+0xD4: list->vf18(&it) (+0x48, begin), then r = list->vf21(&it) (+0x54, next) until r == 0 or r == this[0x100]
// (re-read each time), counting the entries before that (the loop ends on the callee's result; `test ebx,ebx` on this+0xD4 is never taken for an object);
// 0x0042BDC0(n), 0x0042BDC0(this[0x110]); 0x0042BFF0(this+0x11C), 0x0042BFF0(this+0x138) (REFTAB by pointer); 0x0042C030([0x006AC664]) (the queue pointer).
// it is a 12-byte frame slot (esp+0x10 .. the end of the original's 0xC-byte frame).
// EAX = (result of 0x0042C030 & ~0xFF) | 1 (`mov al,1` after the call; 0x0042C030 writes all of EAX: `mov eax,esi`, = sg).
// Receivers: sg is a ZSaveGame (slot 4 pops 2 as 0x0042BDC0's own call shows); receiver unknown slot 18 / 21 (the list member's class: each pushes 1, the loop
// relies on each popping it). Global 0x006AC664 read once (a dword value passed on). Size 490. Verified in tests/lab/CCutSequenceList_Save.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceList_Save(void* self, void* /*edx*/, void* sg) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(s, 8, h2::rd<uint32_t>(s, 8) & 0xFFFFFFBFu);
    static const uint16_t dw1[] = {0x9E, 0xA2, 0xA6, 0xAA, 0xAE, 0xB2, 0xB6};
    for (uint16_t off : dw1) h2::callThis<uint32_t>(0x0042BDC0, sg, h2::rd<uint32_t>(s, off));
    static const uint16_t by[] = {0xC7, 0xC8, 0xC9, 0xCA, 0xC2, 0xC3, 0xC4, 0xC5};
    for (uint16_t off : by) h2::callThis<uint32_t>(0x0042BE00, sg, (uint32_t)h2::rd<uint8_t>(s, off));
    static const uint16_t dw2[] = {0x104, 0x108, 0x10C, 0x118};
    for (uint16_t off : dw2) h2::callThis<uint32_t>(0x0042BDC0, sg, h2::rd<uint32_t>(s, off));
    h2::vcall<uint32_t>(sg, 4, h2::rd<uint32_t>(s, 0xBA), h2::rd<uint32_t>(s, 0x118));
    h2::vcall<uint32_t>(sg, 4, h2::rd<uint32_t>(s, 0xBE), h2::rd<uint32_t>(s, 0x118));
    void* const list = s + 0xD4;
    uint32_t n = 0;
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, (void*)it);
    for (uint32_t r = h2::vcall<uint32_t>(list, 21, (void*)it); r != 0 && r != h2::rd<uint32_t>(s, 0x100); r = h2::vcall<uint32_t>(list, 21, (void*)it)) ++n;
    h2::callThis<uint32_t>(0x0042BDC0, sg, n);
    h2::callThis<uint32_t>(0x0042BDC0, sg, h2::rd<uint32_t>(s, 0x110));
    h2::callThis<uint32_t>(0x0042BFF0, sg, (void*)(s + 0x11C));
    h2::callThis<uint32_t>(0x0042BFF0, sg, (void*)(s + 0x138));
    const uint32_t r = h2::callThis<uint32_t>(0x0042C030, sg, h2::g<uint32_t>(0x006AC664));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
