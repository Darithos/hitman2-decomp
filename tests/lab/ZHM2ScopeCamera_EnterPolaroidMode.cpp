// Differential test: ZHM2ScopeCamera_EnterPolaroidMode (0x004F1190) against the original code. __thiscall, no stack argument, plain RET; EAX = 0 when 0x00424330 returns 0, else the full EAX of 0x004EB980.
// Direct calls mocked: 0x00424330 (own mock: 0 or `robj`, 0x004F11F5), 0x004EBB10 (no stack arg, ECX = r, 0x004F1202), 0x004EB980 (RET 4; NAKED pass-through returning its entry EAX / AL only / random,
// 0x004F122B). Virtual: slot 136 on [this+0x6E] (the mock logs the four dwords behind its pointer argument), slot 31 on [g_pSysInterface+0x170C] (2 args), slot 141 on robj (no args).
// Global g_pSysInterface 0x006A8C64 is a pointer fixture (lab::SysIf). [this+0x6E] points at a camera-child block; this+0x82 is random.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2ScopeCamera_EnterPolaroidMode.cpp"

namespace {
uint8_t* g_e_robj = nullptr;
uint32_t __fastcall e_M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    return (lab::ret32() % 3 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_e_robj));
}
uint32_t __fastcall e_S136(void* self, void*, const uint32_t* p) {
    lab::rec(136, self, p[0], p[1], p[2], p[3]);
    return lab::ret32();
}
uint32_t __cdecl e_H980(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(0x004EB980, ecxv, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void e_M980() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call e_H980
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x004F1190, 173, ZHM2ScopeCamera_EnterPolaroidMode) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F1190;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&e_M424330);
    cm.mock(0x004EBB10, (void*)&lab::MockU32<0x004EBB10>::fn);
    cm.mock(0x004EB980, (void*)&e_M980);
    cm.sites({0x004F11F5, 0x004F1202, 0x004F122B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300], child[0x80], robj[0x40], sub[0x40];
    g_e_robj = robj;
    lab::MockVT cvt, rvt, svt;
    cvt.set(136, (void*)&e_S136);
    svt.set(31, (void*)&lab::MockU32<31, uint32_t, uint32_t>::fn);
    rvt.set(141, (void*)&lab::MockU32<141>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    sc.add(robj, sizeof robj);
    sc.add(sub, sizeof sub);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, robj, sizeof robj);
        lab::fill(c.rng, sub, sizeof sub);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, child);
        lab::putp(child, 0, cvt.slot);
        lab::putp(robj, 0, rvt.slot);
        lab::putp(sub, 0, svt.slot);
        lab::putp(sys.blk, 0x170C, sub);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2ScopeCamera_EnterPolaroidMode(self, nullptr); });
    }
}
