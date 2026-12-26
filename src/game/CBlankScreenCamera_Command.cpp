// CBlankScreenCamera_Command -- 0x004E9980 -- blankscreencamera.cpp (CBlankScreenCamera::Command(unsigned short msg, void* data), PS2 twin): the camera's message handler. The low word of
// msg is compared with the four message ids registered by CBlankScreenCamera_RegisterMessages (this+0x86 / 0x88 / 0x8A / 0x8C):
//   0x86: *(uint32_t*)data = this+0x96; return 0 (the base handler is not called).
//   0x88: this+0x96 = data.
//   0x8A: find the geom "MainCamera" (scene com = 0x00422270(engine), its vf34(name, &ref), 0x00424330(engine, ref) = G), this+0x8E = 0x00424310(engine, G->vf140()) (the
//         camera's current parent as a ref), [this+0x6E]+0x44 |= 0x10000, G->vf155(this+0x92) (re-parent the main camera); then look up "rOSD" (vf34 again) and send
//         MSG_WEAPONSDISPLAYSHOW: O = [this+0x6E], O->vf71(rOSD ref, 0x004206E0(engine, "MSG_WEAPONSDISPLAYSHOW", 0, file, 0x3B), 0).
//   0x8C: "MainCamera" again, G->vf155(this+0x8E) (parent restored), then the same message to "rOSD" with line 0x42 and flag 1.
//   Every path but 0x86 ends in the base handler ZBaseCamera::Command 0x004C4B00(this, msg, data) (thiscall RET 8) and returns its EAX (it always ends in `xor eax,eax`).
// engine = [g_pSysInterface (0x006A8C64) + 0x98], re-read before every engine call as the original does.
//
//   uint32_t __thiscall CBlankScreenCamera_Command(void* this, uint32_t msg, void* data);   // RET 8; ECX = this; msg compared as a WORD, passed on as the full dword
//   EAX = 0 (path 0x86) or the result of 0x004C4B00 (all of EAX: every path of it ends in `xor eax,eax`).
//
// The original keeps both vf34 out-refs in its own stack slot of msg (`lea ecx,[esp+0x14]`: writes own arg slot, thiscall RET 8); here they are locals.
// Two calls are made through small naked preload thunks so EAX at the call is the original's (callee-EAX care for values that reach an argument): G->vf140() is entered with EAX = G
// (its result is passed to 0x00424310), 0x004206E0 (writes only AX) is entered with EAX = O's vtable pointer (its result is passed to O->vf71). O's vtable is read BEFORE the 0x004206E0
// call and vf71 is called through that saved vtable, as in the original.
// Receivers: G = the "MainCamera" geom (ZCAMERA family: slot 140 = 0x00435590 plain RET, slot 155 = 0x00434830 RET 4, the same in every ZCAMERA subclass of classes.json; the
// ZGateLightSpot / ZOMNILIGHT and ZWINPIC / ZLINEOBJ disagreements of the wide scan are other families). O->vf71: 3 arguments (ZGEOM-level 0x0043E460 RET 12; PS2 passes 3).
// Verified in the function lab (tests/lab/CBlankScreenCamera_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(tgt, ecx, eax, a, b, c, d): calls the __thiscall tgt(a, b, c, d) (RET 16) with ECX and EAX preloaded.
__declspec(naked) uint32_t __stdcall BSC_CallThis4Eax(uintptr_t /*tgt*/, void* /*ecx*/, uint32_t /*eax*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, dword ptr [esp + 20]
        mov  ecx, dword ptr [esp + 24]
        mov  eax, dword ptr [esp + 28]
        call edx
        ret  28
    }
}
// __stdcall(obj, eax): obj->vf140() (+0x230, no stack argument) entered with EAX preloaded.
__declspec(naked) uint32_t __stdcall BSC_VCall140Eax(void* /*obj*/, uint32_t /*eax*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x230]
        ret  8
    }
}
void* BSC_Engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
// scene com = 0x00422270(engine); ref = 0; scene->vf34(name, &ref); return ref
uint32_t BSC_FindRef(uint32_t name) {
    void* scene = h2::callThis<void*>(0x00422270, BSC_Engine());
    uint32_t ref = 0;
    h2::vcall<uint32_t>(scene, 34, name, &ref);
    return ref;
}
// O = [this+0x6E]; O->vf71(rOSD, 0x004206E0(engine, "MSG_WEAPONSDISPLAYSHOW", 0, file, line), flag) with O's vtable read before the registry call
void BSC_SendOsd(void* self, uint32_t osdRef, uint32_t line, uint32_t flag) {
    void* o = h2::rdp(self, 0x6E);
    void* vt = h2::rdp(o, 0);
    const uint32_t msgId = BSC_CallThis4Eax(h2::resolveCall(0x004206E0), BSC_Engine(), (uint32_t)(uintptr_t)vt, 0x0068BE34u, 0u, 0x0068BE04u, line);
    h2::vcallOn<uint32_t>(&vt, 71, o, osdRef, msgId, flag);
}
} // namespace

uint32_t __fastcall CBlankScreenCamera_Command(void* self, void* /*edx*/, uint32_t msg, void* data) {
    const uint16_t m = static_cast<uint16_t>(msg);
    if (m == h2::rd<uint16_t>(self, 0x86)) {
        h2::wr<uint32_t>(data, 0, h2::rd<uint32_t>(self, 0x96));
        return 0u;
    }
    if (m == h2::rd<uint16_t>(self, 0x88)) {
        h2::wr<uint32_t>(self, 0x96, (uint32_t)(uintptr_t)data);
    } else if (m == h2::rd<uint16_t>(self, 0x8A)) {
        const uint32_t camRef = BSC_FindRef(0x006862B0u);   // "MainCamera"
        void* g = h2::callThis<void*>(0x00424330, BSC_Engine(), camRef);
        const uint32_t parent = BSC_VCall140Eax(g, (uint32_t)(uintptr_t)g);
        h2::wr<uint32_t>(self, 0x8E, h2::callThis<uint32_t>(0x00424310, BSC_Engine(), parent));
        void* o = h2::rdp(self, 0x6E);
        h2::wr<uint32_t>(o, 0x44, h2::rd<uint32_t>(o, 0x44) | 0x10000u);
        h2::vcall<uint32_t>(g, 155, h2::rd<uint32_t>(self, 0x92));
        const uint32_t osdRef = BSC_FindRef(0x00686370u);   // "rOSD"
        BSC_SendOsd(self, osdRef, 0x3Bu, 0u);
    } else if (m == h2::rd<uint16_t>(self, 0x8C)) {
        const uint32_t camRef = BSC_FindRef(0x006862B0u);   // "MainCamera"
        void* g = h2::callThis<void*>(0x00424330, BSC_Engine(), camRef);
        h2::vcall<uint32_t>(g, 155, h2::rd<uint32_t>(self, 0x8E));
        const uint32_t osdRef = BSC_FindRef(0x00686370u);   // "rOSD"
        BSC_SendOsd(self, osdRef, 0x42u, 1u);
    }
    return h2::callThis<uint32_t>(0x004C4B00, self, msg, data);
}

} // namespace h2::impl
