// Differential test: ZEngineDataBase_HandleLoadGameFailure (0x0041F160) against the original code. Lab v2 + globals: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine block is at +0x98 and
// the original writes sys->0x18A8). Direct calls mocked (tests/lab/callmock.h): 0x00422260 (GetGlobalCom, returns the mock "com" object; logs ECX = the engine block), and the three that
// feed the EAX chain are NAKED pass-throughs that log ECX and their stack arguments and return, half of the time, their ENTRY EAX unchanged: 0x0041CD80 (RET 0, entry EAX = sys),
// 0x0041CC70 (RET 4, entry EAX = the previous result) and 0x00423560 (tail `jmp` site, RET 0, entry EAX = the previous result). The com object's vtable slot 26 (3 stack arguments) is mocked.
// The full 32-bit EAX is compared, so the reimplementation only matches when it preloads EAX at all three calls.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_HandleLoadGameFailure.cpp"

namespace {
uint32_t __cdecl HD(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t nargs, const uint32_t* a) {
    lab::rec(id, ecxv);
    for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
#define PT_MOCK(NAME, ID, NARGS) \
    __declspec(naked) void NAME() { __asm lea edx, [esp + 4] __asm push edx __asm push NARGS __asm push eax __asm push ecx __asm push ID __asm call HD __asm add esp, 20 __asm ret NARGS * 4 }
PT_MOCK(M41CD80, 0x0041CD80, 0)
PT_MOCK(M41CC70, 0x0041CC70, 1)
PT_MOCK(M423560, 0x00423560, 0)
} // namespace

LAB_TEST(0x0041F160, 84, ZEngineDataBase_HandleLoadGameFailure) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041F160;
    lab::CallMocks cm;
    cm.mock(0x00422260, (void*)&lab::MockPtr<0x00422260>::fn);
    cm.mock(0x0041CD80, (void*)&M41CD80);
    cm.mock(0x0041CC70, (void*)&M41CC70);
    cm.mock(0x00423560, (void*)&M423560);
    cm.sites({0x0041F16E, 0x0041F19B, 0x0041F1A7, 0x0041F1AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCom;
    vtCom.set(26, (void*)&lab::MockU32<26, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    alignas(16) uint8_t self[0xC10];
    alignas(16) uint8_t com[0x40];
    lab::g_retPtrs = {com};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        sys.fill(c.rng);
        lab::putp(com, 0, vtCom.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_HandleLoadGameFailure(self, nullptr); });
    }
}
