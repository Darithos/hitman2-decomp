// Differential test: FUN_004fbe20 (0x004FBE20) against the original code. __thiscall, two stack arguments (RET 8; the first is never read, the second goes to the decoder in ECX).
// Global fixture: 0x006A8C64 (lab::SysIf, engine block +0x98). Direct calls mocked: 0x005C1430 (decoder, plain RET, ECX = a2, result stored at this+0x72), 0x00422270 (scene com, no stack
// argument, returns a pointer to a mock object with a vtable) and 0x00424310 (GeomPtrToRef, ONE stack argument: the dword at this+0x6E; the `push 0x10` before it belongs to the vcall).
// Slot 24 of the com object is a NAKED mock with `ret 12` (the real target takes THREE stack arguments: 0x68CD60, ref, 0x10) that logs ECX, the entry EAX and the arguments and
// sometimes leaves EAX unwritten / writes only AL. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004fbe20.cpp"

namespace {
uint32_t Fb_PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl Fb_H24(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(24, self, a, b, d, eaxIn);
    return Fb_PartialEax(eaxIn);
}
__declspec(naked) void Fb_M24() {               // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call Fb_H24
        add  esp, 20
        ret  12
    }
}
alignas(16) uint8_t g_fbCom[0x40];
void* __fastcall Fb_Scene(void* self, void*) { lab::rec(0x00422270, self); return g_fbCom; }
} // namespace

LAB_TEST(0x004FBE20, 77, FUN_004fbe20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004FBE20;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x00422270, (void*)&Fb_Scene);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x004FBE29, 0x004FBE3C, 0x004FBE57});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCom;
    vtCom.set(24, (void*)&Fb_M24);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arg2[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_fbCom, sizeof g_fbCom);
    sc.add(arg2, sizeof arg2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_fbCom, sizeof g_fbCom);
        lab::fill(c.rng, arg2, sizeof arg2);
        sys.fill(c.rng);
        lab::putp(g_fbCom, 0, vtCom.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, arg2); }, [&] { return h2::impl::FUN_004fbe20(self, nullptr, a1, arg2); });
    }
}
