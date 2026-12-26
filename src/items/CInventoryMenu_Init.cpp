// CInventoryMenu_Init -- 0x005481C0 -- hitman2/gui/inventorymenu.cpp: CInventoryMenu::Init(ZWINGROUP*, DBREAD&) (PS2 twin, vtable/high match).
// Reads the menu's resource handles from the DBREAD stream (0x005C1430, the stream's "read one value" method, __thiscall, RET 0, 18 calls) and the
// reference table at this+0x2EF (0x005C10C0 DBREAD::GetRefTab, __thiscall, RET 4); when the OSD text object [g_pSysInterface+0x189C] exists and the
// 17th value (a text table handle) is not 0, looks up the four OSD texts "OSD_Equip" / "OSD_UnEquip" / "OSD_Enter" / "OSD_Exit" through its vtable
// slot 24 (+0x60, two arguments: handle, name). Then resets the menu state (this+0x19E = this+0x13A, six bytes 1/0/1/0/1/0, four bytes 0, three dwords 0),
// registers its 12 messages MSG_ENABLEAVAILABLE .. MSG_WPNCONTROLOFF with the engine (0x004206E0 ZEngineDataBase::RegisterZMsg, __thiscall on
// [g_pSysInterface+0x98], RET 16; AX stored into the WORD fields this+0x72 .. this+0x88) and finally calls slot 3 (+0xC) of the object at
// [g_pSysInterface+0x1704] with (0x006B03A8, "InventoryMenu", 0).
//
//   uint32_t __thiscall CInventoryMenu_Init(CInventoryMenu* this, ZWINGROUP* group, DBREAD* stream);   // RET 8; `group` is not read
//   EAX AT THE RET: the result of the last call, the virtual slot 3 of [g_pSysInterface+0x1704] (receiver class unknown). That callee may return without
//   writing EAX, so it is entered through a naked preload thunk with the EAX the original has there: the full EAX left by the last RegisterZMsg call.
//
// Pop counts of the two virtual slots, from the ORIGINAL's frame (receiver classes unknown): slot 24 is called four times with two pushes each on one
// path that joins the no-call path at 0x0054833F with no stack adjustment, and the epilogue's pops / RET 8 need a balanced ESP, so each call pops 8;
// slot 3 is followed directly by the epilogue (pop edi/esi/ebp/ebx, RET 8), so it pops its 3 pushed dwords (12 bytes).
// Globals: g_pSysInterface 0x006A8C64 (pointer, read unchecked; re-read before every use as in the original; the first slot-24 call uses the
// 0x189C pointer of the null test, the next three re-read it).
// Verified in the function lab (tests/lab/CInventoryMenu_Init.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __stdcall(obj, eaxIn, a, b, c): ECX = obj, EAX = eaxIn, call [[obj]+0xC] with (a, b, c) (the callee pops 12 bytes); returns the callee's EAX.
__declspec(naked) uint32_t __stdcall CInventoryMenu_Init_CallSlot3(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, dword ptr [ecx]
        mov  eax, dword ptr [esp + 20]
        call dword ptr [edx + 0Ch]
        ret  20
    }
}
} // namespace

uint32_t __fastcall CInventoryMenu_Init(void* self, void* /*edx*/, void* /*group*/, void* stream) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    constexpr uintptr_t kRead = 0x005C1430;
    wr<uint32_t>(t, 0x8A, 0u);
    wr<uint32_t>(t, 0x13A, h2::callThis<uint32_t>(kRead, stream));
    wr<uint32_t>(t, 0x13E, h2::callThis<uint32_t>(kRead, stream));
    wr<uint32_t>(t, 0x142, h2::callThis<uint32_t>(kRead, stream));
    wr<uint32_t>(t, 0x146, h2::callThis<uint32_t>(kRead, stream));
    h2::callThis<uint32_t>(0x005C10C0, stream, t + 0x2EF);
    static const uint16_t kHandleOffs[] = {0x14A, 0x14E, 0x156, 0x15E, 0x166, 0x16A, 0x16E, 0x172, 0x176, 0x17A, 0x17E, 0x182};
    for (uint16_t off : kHandleOffs) wr<uint32_t>(t, off, h2::callThis<uint32_t>(kRead, stream));
    const uint32_t textTable = h2::callThis<uint32_t>(kRead, stream);
    wr<uint32_t>(t, 0x186, h2::callThis<uint32_t>(kRead, stream));

    void* osd = rdp(h2::gp(0x006A8C64), 0x189C);
    if (osd != nullptr && textTable != 0) {
        static const uint32_t kOsdNames[] = {0x00692378, 0x00692368, 0x00691580, 0x00691574};   // "OSD_Equip", "OSD_UnEquip", "OSD_Enter", "OSD_Exit"
        static const uint16_t kOsdOffs[] = {0x18A, 0x18E, 0x192, 0x196};
        for (int i = 0; i < 4; ++i) {
            if (i != 0) osd = rdp(h2::gp(0x006A8C64), 0x189C);
            wr<uint32_t>(t, kOsdOffs[i], h2::vcall<uint32_t>(osd, 24, textTable, kOsdNames[i]));
        }
    }

    wr<uint32_t>(t, 0x19E, rd<uint32_t>(t, 0x13A));
    wr<uint8_t>(t, 0x1AA, 1);
    wr<uint8_t>(t, 0x1AB, 0);
    wr<uint8_t>(t, 0x1AC, 1);
    wr<uint8_t>(t, 0x1AD, 0);
    wr<uint8_t>(t, 0x1AE, 1);
    wr<uint8_t>(t, 0x1AF, 0);
    wr<uint8_t>(t, 0x1B0, 0);
    wr<uint8_t>(t, 0x1B1, 0);
    wr<uint8_t>(t, 0x1B2, 0);
    wr<uint8_t>(t, 0x1B3, 0);
    wr<uint32_t>(t, 0x19A, 0u);
    wr<uint32_t>(t, 0x1A2, 0u);
    wr<uint32_t>(t, 0x1A6, 0u);

    // MSG_ENABLEAVAILABLE .. MSG_WPNCONTROLOFF, source lines 0xF3 .. 0xFE of "Z:\code\hitman2\gui\inventoryMenu.cpp" (0x006922A0)
    static const uint32_t kMsgNames[] = {0x0069232C, 0x00692318, 0x00692304, 0x00692290, 0x006922F0, 0x006922DC,
                                         0x00692270, 0x00692264, 0x00692284, 0x00692278, 0x00692340, 0x00692354};
    uint32_t last = 0;
    for (uint32_t i = 0; i < 12; ++i) {
        last = h2::callThis<uint32_t>(0x004206E0, rdp(h2::gp(0x006A8C64), 0x98), kMsgNames[i], 0u, 0x006922A0u, 0xF3u + i);
        wr<uint16_t>(t, 0x72 + 2 * i, static_cast<uint16_t>(last));
    }
    void* const prof = rdp(h2::gp(0x006A8C64), 0x1704);
    return CInventoryMenu_Init_CallSlot3(prof, last, 0x006B03A8u, 0x00690BDCu, 0u);   // (0x006B03A8, "InventoryMenu", 0)
}

} // namespace h2::impl
