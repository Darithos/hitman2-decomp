// FUN_0052eb30 -- 0x0052EB30 -- briefingmenu.cpp: message handler of the briefing menu (slot 13 of vtable 0x00659A28, which the ctor 0x00530E20 stores at 0x00530E82; no direct
// caller): dispatches on the 16-bit message id against the ids the menu registered at this+0x604 .. this+0x60E.
//
//   uint32_t __thiscall FUN_0052eb30(void* this, uint32_t msg, void* data);   // RET 8; only the low word of msg is compared; EAX = 0 on every path
//
//   msg == [this+0x604]: b = (data != 0); slot = (msg & ~0xFF) | b   (the original writes b into the low byte of its own msg argument slot and passes that dword / its address)
//       0x0052F610(this, slot, 0) ; b ? 0x0052F320(this) : 0x0052F330(this)
//       scene = 0x00422270(eng) ; ref = 0 ; scene.vf34(0x00686370, &ref)        (slot 0x88/4 = 34 of the scene CCom, 2 args: receiver unknown slot 34, mocked RET 8)
//       w = [this+0x6E] ; id = 0x004206E0(eng, 0x00690A84, 0, 0x0069094C, 0x211)  (RegisterZMsg, __thiscall RET 16, entered with EAX = g_pSysInterface: preload thunk, its full EAX is passed on)
//       w.vf71(ref, id, &slot)                                                 (slot 0x11C/4 = 71, 3 args: receiver unknown slot 71; the &slot push precedes the 0x004206E0 call
//                                                                               (nested call) and the epilogue balances only when slot 71 pops 12: mocked so)
//   msg == [this+0x60C]: 0x0052F610(this, 1, 0) ; byte [this+0x67E] = 0
//   msg == [this+0x608]: 0x0052FC20(this, data)        msg == [this+0x606]: 0x0052ECA0(this, data)        msg == [this+0x60A]: 0x0052FCB0(this, data)   (all RET 4, ECX = this)
//   msg == [this+0x60E]: *(uint32_t*)data = byte [this+0x67F]
//   msg == 0x8000: if (this->vf34(data) & 0xFF) byte [data+0x10] = 1          (slot 0x88/4 = 34 of this: vtable 0x00659A28 slot 34 = 0x0054C000 WndMessage, RET 4; only AL is tested)
// writes own arg slot (msg, RET 8: callee-pop, the caller's slot is dropped). eng = [[g_pSysInterface]+0x98], g_pSysInterface re-read where the original re-reads it.
// Verified in the function lab (tests/lab/FUN_0052eb30.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push d,c,b,a ; call edx    (0x004206E0: __thiscall, 4 stack args, may return with only AX written)
__declspec(naked) uint32_t __stdcall F52EB30_CallEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall FUN_0052eb30(void* self, void* /*edx*/, uint32_t msg, void* data) {
    const uint16_t m = (uint16_t)msg;
    if (m == h2::rd<uint16_t>(self, 0x604)) {
        const uint8_t b = data != nullptr ? 1 : 0;
        uint32_t slot = (msg & 0xFFFFFF00u) | b;
        h2::callThis<uint32_t>(0x0052F610, self, slot, 0u);
        if (b != 0) h2::callThis<uint32_t>(0x0052F320, self);
        else h2::callThis<uint32_t>(0x0052F330, self);
        void* const scene = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
        uint32_t ref = 0;
        h2::vcall<uint32_t>(scene, 34, 0x00686370u, &ref);
        void* const sys = h2::gp(0x006A8C64);
        void* const w = h2::rdp(self, 0x6E);
        const uint32_t id = F52EB30_CallEax4(h2::resolveCall(0x004206E0), h2::rdp(sys, 0x98), (uint32_t)(uintptr_t)sys, 0x00690A84u, 0u, 0x0069094Cu, 0x211u);
        h2::vcall<uint32_t>(w, 71, ref, id, &slot);
        return 0u;
    }
    if (m == h2::rd<uint16_t>(self, 0x60C)) {
        h2::callThis<uint32_t>(0x0052F610, self, 1u, 0u);
        h2::wr<uint8_t>(self, 0x67E, 0);
        return 0u;
    }
    if (m == h2::rd<uint16_t>(self, 0x608)) {
        h2::callThis<uint32_t>(0x0052FC20, self, data);
        return 0u;
    }
    if (m == h2::rd<uint16_t>(self, 0x606)) {
        h2::callThis<uint32_t>(0x0052ECA0, self, data);
        return 0u;
    }
    if (m == h2::rd<uint16_t>(self, 0x60A)) {
        h2::callThis<uint32_t>(0x0052FCB0, self, data);
        return 0u;
    }
    if (m == h2::rd<uint16_t>(self, 0x60E)) {
        h2::wr<uint32_t>(data, 0, (uint32_t)h2::rd<uint8_t>(self, 0x67F));
        return 0u;
    }
    if (m == 0x8000u) {
        if ((h2::vcall<uint32_t>(self, 34, data) & 0xFFu) != 0) h2::wr<uint8_t>(data, 0x10, 1);
    }
    return 0u;
}

} // namespace h2::impl
