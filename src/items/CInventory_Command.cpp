// CInventory_Command -- 0x0049E270 -- CInventory::Command(unsigned short msg, void* data) (inventory.cpp): the inventory's message handler. Compares the
// low word of msg with twelve registered message ids (WORD globals 0x006ACA40..0x006ACA56, read one at a time in the original's order) and dispatches:
// forward the message to the referenced geom, set / clear the dword at +0x72, call one of the inventory helpers, walk the item list at +0x122 handing every
// element to data->vf1, or return the list's address through data.
//
//   uint32_t __thiscall CInventory_Command(CInventory* this, uint32_t msg, void* data);   // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   id 0x6ACA52 or 0x6ACA50: geom = GeomRefToPtr(db, [this+0x72]) (0x00424330; db = [g_pSysInterface+0x98]); if geom: geom->vf70(msg (full dword), data, 0)
//   id 0x6ACA56: [this+0x72] = data            id 0x6ACA54: [this+0x72] = 0
//   id 0x6ACA48: 0x0049E5C0(this, data)        id 0x6ACA46: 0x0049E8E0(this, data)       (__thiscall, 1 arg, RET 4)
//   id 0x6ACA42: if data: list = this+0x122; list->vf18(&cell); e = list->vf20(&cell); while (cell) { data->vf1(e); e = list->vf20(&cell); }
//   id 0x6ACA40: *data = this+0x122
//   id 0x6ACA4E / 0x6ACA4C / 0x6ACA4A / 0x6ACA44: 0x0049DFF0 / 0x0049EAB0 / 0x0049EC40 / 0x0049ECE0 (__thiscall, no arg, RET)
//
// Callee-EAX: the element e handed to data->vf1 is the virtual list->vf20 result, entered with EAX = &cell (first call) or EAX = the list's
// vtable pointer (the calls inside the loop) in the original: the calls go through the naked preload thunks CInvCmd_Next / CInvCmd_NextVt. Slots: geom (ZGEOM family) slot 70 (+0x118) pops 3 (ZGEOM 0x006412F8: 0x0043E4A0 RET 12; only the
// UI class ZWINOBJSPRITEHOLDER differs); list slots 18 (+0x48) / 20 (+0x50) and data slot 1 (+4): one argument each (receivers loaded from memory: receiver
// unknown; the same list shape as CInventory_Load2). The `lea esi,[ecx+0x122] ; test esi,esi ; jz` null test is kept (it cannot fire for a real object).
// Globals: g_pSysInterface 0x006A8C64 (pointer, unchecked), 12 WORD ids 0x006ACA40..0x006ACA56 (read only). Verified in tests/lab/CInventory_Command.cpp.
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// list->vf20(cell) with EAX = cell at the call (as the original's `lea eax,[esp+8] ; push eax ; call [edx+0x50]`).
__declspec(naked) uint32_t __stdcall CInvCmd_Next(void* /*list*/, uint32_t* /*cell*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
// list->vf20(cell) with EAX = the list's vtable pointer at the call (the loop's `mov eax,[esi] ; lea ecx,[esp+8] ; push ecx ; call [eax+0x50]`).
__declspec(naked) uint32_t __stdcall CInvCmd_NextVt(void* /*list*/, uint32_t* /*cell*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x50]
        ret  8
    }
}
}

uint32_t __fastcall CInventory_Command(void* self, void* /*edx*/, uint32_t msg, void* data) {
    const uint16_t id = (uint16_t)msg;
    uint8_t* const p = (uint8_t*)self;
    if (id == h2::g<uint16_t>(0x006ACA52) || id == h2::g<uint16_t>(0x006ACA50)) {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
        void* const geom = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
        if (geom) h2::vcall<uint32_t>(geom, 70, msg, data, 0u);
        return 0;
    }
    if (id == h2::g<uint16_t>(0x006ACA56)) { h2::wr<uint32_t>(self, 0x72, (uint32_t)(uintptr_t)data); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA54)) { h2::wr<uint32_t>(self, 0x72, 0u); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA48)) { h2::callThis<uint32_t>(0x0049E5C0, self, data); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA46)) { h2::callThis<uint32_t>(0x0049E8E0, self, data); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA42)) {
        if (data == nullptr) return 0;
        void* const list = p + 0x122;
        if (list == nullptr) return 0;
        // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
        uint32_t cell[3];
        h2::vcall<uint32_t>(list, 18, cell);
        uint32_t e = CInvCmd_Next(list, cell);
        while (cell[0] != 0) {
            h2::vcall<uint32_t>(data, 1, e);
            e = CInvCmd_NextVt(list, cell);
        }
        return 0;
    }
    if (id == h2::g<uint16_t>(0x006ACA40)) { h2::wr<uint32_t>(data, 0, (uint32_t)(uintptr_t)(p + 0x122)); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA4E)) { h2::callThis<uint32_t>(0x0049DFF0, self); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA4C)) { h2::callThis<uint32_t>(0x0049EAB0, self); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA4A)) { h2::callThis<uint32_t>(0x0049EC40, self); return 0; }
    if (id == h2::g<uint16_t>(0x006ACA44)) { h2::callThis<uint32_t>(0x0049ECE0, self); return 0; }
    return 0;
}

} // namespace h2::impl
