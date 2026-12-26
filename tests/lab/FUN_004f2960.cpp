// Differential test: FUN_004f2960 (0x004F2960) against the original code. __stdcall-like (ECX unread), RET 4, one argument `flag`; EAX = 0 on the early exits, else the full EAX of the last virtual call.
// Direct calls mocked: 0x00422270 (own mock = the real `lea eax,[ecx+0x1C4B]`, mocked at 0x004F296E), 0x00424330 (own mock: 0 or the object `robj`, 0x004F299F). Virtual objects (each with its own MockVT):
// A = engine+0x1C4B (slot 34, writes the out dword), robj (slot 309 -> 0 or sobj), sobj (slot 48 1 arg, slot 177 -> 0 or tobj), tobj (slot 48 NAKED pass-through: entry EAX / AL only / random).
// Global g_pSysInterface 0x006A8C64 is a pointer fixture (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004f2960.cpp"

namespace {
uint8_t *g_a_robj = nullptr, *g_a_sobj = nullptr, *g_a_tobj = nullptr;
uint32_t __fastcall a_M422270(void* ecxv, void*) {
    lab::rec(0x00422270, ecxv);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ecxv)) + 0x1C4Bu;
}
uint32_t __fastcall a_M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    return (lab::ret32() % 4 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_a_robj));
}
uint32_t __fastcall a_S34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall a_S309(void* self, void*) {
    lab::rec(309, self);
    return (lab::ret32() % 4 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_a_sobj));
}
uint32_t __fastcall a_S177(void* self, void*) {
    lab::rec(177, self);
    return (lab::ret32() % 4 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_a_tobj));
}
uint32_t __cdecl a_H48(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(48, ecxv, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void a_M48t() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call a_H48
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x004F2960, 134, FUN_004f2960) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x004F2960;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&a_M422270);
    cm.mock(0x00424330, (void*)&a_M424330);
    cm.sites({0x004F296E, 0x004F299F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t robj[0x40], sobj[0x40], tobj[0x40];
    g_a_robj = robj; g_a_sobj = sobj; g_a_tobj = tobj;
    lab::MockVT avt, rvt, svt, tvt;
    avt.set(34, (void*)&a_S34);
    rvt.set(309, (void*)&a_S309);
    svt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    svt.set(177, (void*)&a_S177);
    tvt.set(48, (void*)&a_M48t);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(robj, sizeof robj);
    sc.add(sobj, sizeof sobj);
    sc.add(tobj, sizeof tobj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, robj, sizeof robj);
        lab::fill(c.rng, sobj, sizeof sobj);
        lab::fill(c.rng, tobj, sizeof tobj);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, avt.slot);
        lab::putp(robj, 0, rvt.slot);
        lab::putp(sobj, 0, svt.slot);
        lab::putp(tobj, 0, tvt.slot);
        const uint32_t flag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(flag); }, [&] { return h2::impl::FUN_004f2960(nullptr, nullptr, flag); });
    }
}
