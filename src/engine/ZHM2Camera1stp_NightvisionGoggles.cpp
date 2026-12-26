// ZHM2Camera1stp_NightvisionGoggles -- 0x004ECE90 -- hm2camera1stp.cpp (ZHM2Camera1stp::NightvisionGoggles(bool on)): switches the night-vision goggles on or off when the state byte
// this+0x1E1 differs from `on`.
//   on:  this+0x1E1 = 1, [[g_pSysInterface]+0x170C]+0x10 = 1; id of the name 0x00684994 from the engine's name table (0x00422270(engine), vf34 into a local cleared first); 0x00424330(engine, id)
//        (result unused); when the effect object e = this+0x1E2: 0x004EEE90(e), e+0x197 = this+0x6E, [sys+0x170C]->vf31(e, 1200.0f), [e+0x197]+0x181 = 6.0f, [e+0x197]+0x18A = 1,
//        0x004EEDB0(e, 0), e->vf12(); then the id lookup again and flag = 1.
//   off: this+0x1E1 = 0, [sys+0x170C]+0x10 = 0; when e: e->vf11(), 0x004EEDB0(e, 1), [e+0x197]+0x181 = 1.0f, [e+0x197]+0x18A = 0, [sys+0x170C]->vf34(e), e+0x197 = 0; then the id lookup, flag = 0.
//   both: return [this+0x6E]->vf71(id, word this+0x1EA, flag).
//
//   uint32_t __thiscall ZHM2Camera1stp_NightvisionGoggles(void* this, bool on);   // RET 4; ECX = this
//   EAX: no change (on == state): the CALLER's EAX with AL = the state byte this+0x1E1 (`mov al,[edi+0x1e1]`; entryEax); otherwise the result of vf71, which is entered with EAX = id
//   (`mov eax,[esp+0x18]` pushes it): called through the naked preload thunk below (callee-EAX rule: the slot may return without writing EAX).
//
// g_pSysInterface is re-read at every use as the original does; the lookups' out local is a single dword (the original's frame slot). Slots (byte offset / 4): 0x88 = 34 (names object: 2 args;
// the +0x170C object: 1 arg), 0x7C = 31 (2 args), 0x30 = 12, 0x2C = 11, 0x11C = 71 (3 args; the control object at this+0x6E, the same slot CAction_Run calls with three arguments).
// Verified in the function lab (tests/lab/ZHM2Camera1stp_NightvisionGoggles.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(obj, id, word, flag): obj->vf71(id, word, flag) entered with EAX = id (as the original), result in EAX unchanged.
__declspec(naked) uint32_t __stdcall ZHM2Camera1stp_NightvisionGoggles_Vf71(void* /*obj*/, uint32_t /*id*/, uint32_t /*word*/, uint32_t /*flag*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x11c]
        ret  16
    }
}
uint32_t ZHM2Camera1stp_NightvisionGoggles_Lookup() {
    void* names = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t id = 0;
    h2::vcall<uint32_t>(names, 34, 0x00684994u, &id);
    return id;
}
} // namespace

uint32_t __fastcall ZHM2Camera1stp_NightvisionGoggles(void* self, uint32_t entryEax, uint32_t on) {
    const uint8_t state = h2::rd<uint8_t>(self, 0x1E1);
    if ((uint8_t)on == 0 ? state == 0 : state != 0) return (entryEax & 0xFFFFFF00u) | state;
    uint32_t id, flag;
    if ((uint8_t)on != 0) {
        h2::wr<uint8_t>(self, 0x1E1, 1);
        h2::wr<uint8_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 0x10, 1);
        id = ZHM2Camera1stp_NightvisionGoggles_Lookup();
        h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), id);
        void* e = h2::rdp(self, 0x1E2);
        if (e != nullptr) {
            h2::callThis<uint32_t>(0x004EEE90, e);
            h2::wr<uint32_t>(e, 0x197, h2::rd<uint32_t>(self, 0x6E));
            h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 31, e, 0x44960000u);   // 1200.0f
            h2::wr<uint32_t>(h2::rdp(e, 0x197), 0x181, 0x40C00000u);                     // 6.0f
            h2::wr<uint32_t>(h2::rdp(e, 0x197), 0x18A, 1u);
            h2::callThis<uint32_t>(0x004EEDB0, e, 0u);
            h2::vcall<uint32_t>(e, 12);
        }
        id = ZHM2Camera1stp_NightvisionGoggles_Lookup();
        flag = 1;
    } else {
        h2::wr<uint8_t>(self, 0x1E1, 0);
        h2::wr<uint8_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 0x10, 0);
        void* e = h2::rdp(self, 0x1E2);
        if (e != nullptr) {
            h2::vcall<uint32_t>(e, 11);
            h2::callThis<uint32_t>(0x004EEDB0, e, 1u);
            h2::wr<uint32_t>(h2::rdp(e, 0x197), 0x181, 0x3F800000u);                     // 1.0f
            h2::wr<uint32_t>(h2::rdp(e, 0x197), 0x18A, 0u);
            h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 34, e);
            h2::wr<uint32_t>(e, 0x197, 0u);
        }
        id = ZHM2Camera1stp_NightvisionGoggles_Lookup();
        flag = 0;
    }
    return ZHM2Camera1stp_NightvisionGoggles_Vf71(h2::rdp(self, 0x6E), id, h2::rd<uint16_t>(self, 0x1EA), flag);
}

} // namespace h2::impl
