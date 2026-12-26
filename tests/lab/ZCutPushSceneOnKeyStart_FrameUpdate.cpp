// Differential test: ZCutPushSceneOnKeyStart_FrameUpdate (0x00497320, __thiscall, plain RET) against the original code. Global fixture g_pSysInterface: +0x98 = the engine object (ECX of the
// mocked 0x0041CD80 / 0x0041CC70), +0x1704 = a mock object whose vtable slot 11 (call [edx+0x2C], 2 stack args, RET 8) is a NAKED pass-through mock (sometimes returns its entry EAX =
// this[0x76], sometimes only AL replaced, sometimes a full random value; AL is zero about a third of the time). EAX = the vcall result (AL == 0) or the full result of 0x0041CC70.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCutPushSceneOnKeyStart_FrameUpdate.cpp"

namespace {
uint32_t __cdecl fupsk_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(11, self, a, b, eaxIn);
    const uint32_t x = lab::ret32();
    switch (x % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((lab::ret32() % 3 == 0) ? 0u : (lab::ret32() & 0xFFu));
        default: return (lab::ret32() % 3 == 0) ? (lab::ret32() & 0xFFFFFF00u) : lab::ret32();
    }
}
__declspec(naked) void fupsk_M11() { __asm { push dword ptr [esp + 8]
                                             push dword ptr [esp + 8]
                                             push ecx
                                             push eax
                                             call fupsk_H
                                             add  esp, 16
                                             ret  8 } }
} // namespace

LAB_TEST(0x00497320, 68, ZCutPushSceneOnKeyStart_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00497320;
    lab::CallMocks cm;
    cm.mock(0x0041CD80, (void*)&lab::MockU32<0x0041CD80>::fn);
    cm.mock(0x0041CC70, (void*)&lab::MockU32<0x0041CC70, uint32_t>::fn);
    cm.sites({0x00497349, 0x0049735D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(11, (void*)&fupsk_M11);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.blk, 0x1704, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCutPushSceneOnKeyStart_FrameUpdate(self, nullptr); });
    }
}
