// Differential test: ZWINOBJ_vf048 (0x004B9640) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x98 object is the engine object.
// 0x0041CDB0 / 0x0041CDA0 (inc/dec of a counter, EAX untouched by the real code) are mocked by naked EAX pass-throughs that log ECX; 0x0043D200 (RET 4, full EAX) returns a scripted value.
// The 0x0043D200 mock sometimes re-points sys->0x98 at a second engine block and sometimes switches the global g_pSysInterface itself to a second system block, so the re-reads of
// the global and of its +0x98 field after the call are proven (a version that reads either only once fails).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf048.cpp"

namespace {
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
uint8_t* g_engine2 = nullptr;

uint32_t __fastcall M43D200(void* ecx, void*, uint32_t arg) {
    lab::rec(0x0043D200, ecx, arg);
    const uint32_t r = lab::ret32();
    const uint32_t sel = lab::ret32() % 4;
    if (sel == 1) lab::putp(g_sysA->blk, 0x98, g_engine2);                       // sys->0x98 changes during the call
    else if (sel == 2) g_sc->globalPtr(0x006A8C64, g_sysB->blk, 0);              // the global pointer itself changes
    return r;
}
void __cdecl LogEcx(uint32_t site, void* ecx) { lab::rec(site, ecx); }
__declspec(naked) void MPass41CDB0() {                                           // __thiscall, no args; EAX, untouched like the real `dec [ecx+0xBB3]; ret`
    __asm {
        push eax
        push ecx
        push 0x0041CDB0
        call LogEcx
        add  esp, 8
        pop  eax
        ret
    }
}
__declspec(naked) void MPass41CDA0() {
    __asm {
        push eax
        push ecx
        push 0x0041CDA0
        call LogEcx
        add  esp, 8
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x004B9640, 52, ZWINOBJ_vf048) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = the 0x0043D200 result (full 32 bits compared)
    const Fn original = (Fn)0x004B9640;
    lab::CallMocks cm;
    cm.mock(0x0041CDB0, (void*)&MPass41CDB0);
    cm.mock(0x0043D200, (void*)&M43D200);
    cm.mock(0x0041CDA0, (void*)&MPass41CDA0);
    cm.sites({0x004B964E, 0x004B965A, 0x004B966B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t engine2[0x40];
    lab::SysIf sysA, sysB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(engine2, sizeof engine2);
    sysA.declare(sc);                                                           // g_pSysInterface := sysA.blk
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    g_sc = &sc; g_sysA = &sysA; g_sysB = &sysB; g_engine2 = engine2;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, engine2, sizeof engine2);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        sc.globalPtr(0x006A8C64, sysA.blk, 0);                                  // the mock may have switched it last iteration
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZWINOBJ_vf048(self, nullptr, arg); });
    }
    sc.globalPtr(0x006A8C64, sysA.blk, 0);
}
