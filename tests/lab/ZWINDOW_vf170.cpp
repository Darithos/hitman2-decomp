// Differential test: ZWINDOW_vf170 (0x004C4220) against the original code. Global fixture: 0x006A8C64 (lab::SysIf; its engine object carries at +0x1C4B, UNALIGNED, the scene COM object that
// 0x00422270 returns: it has a mock vtable). 0x00424330 is mocked (random full EAX, returned by the function). 0x00422270 (`lea eax,[ecx+0x1C4B]; ret`) runs for real. Slot 34 of the COM object
// (2 stack args: the address of a .data constant and the address of a stack dword, RET 8) logs the constant and the dword's value BEFORE it writes (the function initialises it to 0) and then
// sometimes writes a random value into it (that value goes to 0x00424330). The stack address itself is not logged.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOW_vf170.cpp"

namespace {
uint32_t __cdecl HV2(void* ecxv, uint32_t /*eaxIn*/, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t p) {
    uint32_t* local = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    lab::rec(id, ecxv, a, *local);
    if (lab::ret32() % 4 != 0) *local = lab::ret32();
    return lab::ret32();
}
__declspec(naked) void M34() { __asm { push dword ptr [esp + 8]
                                      push dword ptr [esp + 8]
                                      push 34
                                      push edx
                                      push eax
                                      push ecx
                                      call HV2
                                      add  esp, 24
                                      ret  8 } }
} // namespace

LAB_TEST(0x004C4220, 95, ZWINDOW_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C4220;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004C4234, 0x004C4278});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::MockVT vtCom;
    vtCom.set(34, (void*)&M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, vtCom.slot);                                      // the COM object lives inside the engine block, unaligned
        if (c.rng.coin()) lab::put32(self, 0x64, 0);                                    // no reference: the COM path
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOW_vf170(self, nullptr); });
    }
}
