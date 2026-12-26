// Differential test: ZPlayer_vf336 (0x0045F410) against the original code. Global fixture: g_pSysInterface (sysif.h) whose +0x189C holds a helper object H (or null) with a mock vtable:
// slot 0x60 (index 24, RET 8; a naked mock that may return its entry EAX = the id at this+0xB2E, only AL, a random EAX or 0: the preload of EAX is checked by the full-EAX result path
// and by the argument of 0x00441320). It may also CHANGE what the function reads afterwards: this+8 and this's vtable pointer (two vtables whose slot 9 logs different ids: both are
// read after the helper call in the original). Slot 9 of `this` (RET 0) and the direct 0x00441320 (RET 0x18, 6 args, result = EAX) are mocked.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf336.cpp"

namespace {
struct Chaos {
    uint8_t* self = nullptr;
    lab::MockVT* vtA = nullptr;
    lab::MockVT* vtB = nullptr;
} g_ch;

uint32_t __cdecl H24(void* obj, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    lab::rec(24, obj, a1, a2, eaxIn, edxIn);                                    // eaxIn = the id (mov eax,[this+0xB2E]); edxIn = the helper's vtable pointer
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_ch.self, 8, lab::ret32());
    if (r & 2) lab::putp(g_ch.self, 0, (lab::get32(g_ch.self, 0) == (uint32_t)(uintptr_t)g_ch.vtA->slot) ? (void*)g_ch.vtB->slot : (void*)g_ch.vtA->slot);
    switch ((r >> 8) % 4) {
        case 0: return eaxIn;                                                   // writes no EAX: the original's EAX = the id
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written
        case 2: return lab::ret32();
        default: return 0u;
    }
}
__declspec(naked) void M24() {                                                  // __thiscall(ecx), 2 stack args, RET 8: H24(ecx, eax, edx, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call H24
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0045F410, 85, ZPlayer_vf336) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = 0 on the early exits, else the result of 0x00441320
    const Fn original = (Fn)0x0045F410;
    lab::CallMocks cm;
    cm.mock(0x00441320, (void*)&lab::MockU32<0x00441320, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0045F456});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, hvt;
    vtA.set(9, (void*)&lab::MockU32<9>::fn);
    vtB.set(9, (void*)&lab::MockU32<0x109>::fn);
    hvt.set(24, (void*)&M24);
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t H[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(H, sizeof H);
    sys.declare(sc);
    g_ch.self = self; g_ch.vtA = &vtA; g_ch.vtB = &vtB;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, H, sizeof H);
        sys.fill(c.rng);
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtA.slot : (void*)vtB.slot);
        lab::putp(H, 0, hvt.slot);
        lab::putp(sys.blk, 0x189C, (c.rng.below(6) == 0) ? nullptr : (void*)H);
        if (c.rng.below(6) == 0) lab::put32(self, 0xB2E, 0);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZPlayer_vf336(self, nullptr, arg); });
    }
}
