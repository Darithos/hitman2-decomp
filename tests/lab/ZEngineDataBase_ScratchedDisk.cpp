// Differential test: ZEngineDataBase_ScratchedDisk (0x004234F0) against the original code (a `void __fastcall f(void)`). Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine block
// is at +0x98). Direct calls mocked at their call sites: 0x00422260 (GetGlobalCom: a NAKED mock that preserves ECX and EDX like the real two-instruction callee, returns the "com" object, logs ECX),
// 0x0041D090 (GetSceneName, __thiscall, no stack arguments: the original calls it with ECX still holding the engine object, the log shows it), 0x0041CD80 (RET 0), 0x0041CC70 (RET 4) and the tail
// target 0x00423560 (a NAKED pass-through, RET 0, logging ECX and returning its ENTRY EAX = the g_pSysInterface pointer half of the time). The com object's slot 16 takes the THREE stack
// arguments (address constant, scene name, 0xC), RET 0xC. The full 32-bit EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_ScratchedDisk.cpp"

namespace {
bool g_allPass = false;
uint32_t __cdecl H423560(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00423560u, ecxv);
    const uint32_t r = lab::ret32();
    return (g_allPass || (r & 1)) ? eaxIn : lab::ret32();
}
__declspec(naked) void M423560() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H423560
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H422260(void* ecxv) {
    lab::rec(0x00422260u, ecxv);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(lab::retPtr()));
}
__declspec(naked) void M422260() {          // returns the com object; ECX and EDX survive like in the real callee
    __asm {
        push ecx
        push edx
        push ecx
        call H422260
        add  esp, 4
        pop  edx
        pop  ecx
        ret
    }
}
} // namespace

LAB_TEST(0x004234F0, 97, ZEngineDataBase_ScratchedDisk) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x004234F0;
    lab::CallMocks cm;
    cm.mock(0x00422260, (void*)&M422260);
    cm.mock(0x0041D090, (void*)&lab::MockU32<0x0041D090>::fn);
    cm.mock(0x0041CD80, (void*)&lab::MockU32<0x0041CD80>::fn);
    cm.mock(0x0041CC70, (void*)&lab::MockU32<0x0041CC70, uint32_t>::fn);
    cm.mock(0x00423560, (void*)&M423560);
    cm.sites({0x004234FD, 0x00423508, 0x00423524, 0x0042353A, 0x0042354C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtComA, vtComB;
    vtComA.set(16, (void*)&lab::MockU32<16, uint32_t, uint32_t, uint32_t>::fn);
    vtComB.set(16, (void*)&lab::MockU32<16, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    alignas(16) uint8_t com[0x40];
    lab::g_retPtrs = {com};
    lab::Scene sc;
    sc.add(com, sizeof com);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, com, sizeof com);
        sys.fill(c.rng);
        lab::putp(com, 0, (i & 1) ? vtComA.slot : vtComB.slot);
        g_allPass = (i % 5) == 0;
        void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));       // ECX/EDX at entry: not used by the original
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e, e); }, [&] { return h2::impl::ZEngineDataBase_ScratchedDisk(e, e); });
    }
}
