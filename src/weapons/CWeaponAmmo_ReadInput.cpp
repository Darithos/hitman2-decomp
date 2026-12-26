// CWeaponAmmo_ReadInput -- 0x005606D0 -- reads the ammo HUD element's setup from a script argument stream: six geometry references (each read with 0x005C1430 and turned into a
// pointer with 0x00424330) stored to this+0x172 .. this+0x186, one more value to this+0x72, clears the six 12-byte vectors this+0x126 .. this+0x16D, then hands its own geometry
// to the scene: scene.vf24(0x0068F910, GeomPtrToRef([this+0x6E]), 0x10).
//
//   uint32_t __thiscall CWeaponAmmo_ReadInput(void* this, ZArgStream* in);   // RET 4
//
//   0x005C1430(in): __thiscall RET 0, reads the next argument, writes EAX on every path (`mov eax,edx` before each ret)
//   0x00424330 / 0x00424310 (GeomRefToPtr / GeomPtrToRef): __thiscall on [[g_pSysInterface]+0x98], RET 4 (g_pSysInterface re-read before each, as the original does)
//   0x00422270 (GetSceneCom): __thiscall RET 0 on the engine object
//   scene.vf24(0x0068F910, ref, 0x10): slot 0x60/4 = 24 of the scene CCom (a loaded pointer: receiver unknown slot 24); the 0x10 push precedes the 0x00424310 call (nested call)
//   and the epilogue balances only when slot 24 pops 12: mocked so.
// EAX: the slot 24 result; called through a naked thunk entered with EAX = the 0x00424310 result, as in the original (callee-EAX rule).
// Verified in the function lab (tests/lab/CWeaponAmmo_ReadInput.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push c,b,a ; call [edx+0x60]
__declspec(naked) uint32_t __stdcall CWARI_V24Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x60]
        ret  20
    }
}
} // namespace

uint32_t __fastcall CWeaponAmmo_ReadInput(void* self, void* /*edx*/, void* in) {
    static const uint32_t geomsAt[6] = {0x172, 0x176, 0x17A, 0x17E, 0x182, 0x186};
    for (uint32_t off : geomsAt) {
        const uint32_t v = h2::callThis<uint32_t>(0x005C1430, in);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
        h2::wr<uint32_t>(self, off, g);
    }
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1430, in));
    for (uint32_t base = 0x126; base <= 0x162; base += 0xC) {
        h2::wr<uint32_t>(self, base + 8, 0);
        h2::wr<uint32_t>(self, base + 4, 0);
        h2::wr<uint32_t>(self, base, 0);
    }
    void* const scene = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    const uint32_t w = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), w);
    return CWARI_V24Eax(scene, ref, 0x0068F910u, ref, 0x10u);
}

} // namespace h2::impl
