// Differential test: ZHitmanActionAttachBomb_NotifyActors (0x00523020, static helper: no `this`, no stack argument, plain RET) against the original code.
// g_pSysInterface uses the shared fixture (sysif.h); the object at [[sys+0x98]+0xAD8] (`holder`) has a mock vtable whose slot 144 (`call [edx+0x240]`, two stack arguments, RET 8) is a NAKED EAX pass-
// through mock returning either its entry EAX (= the g_pSysInterface pointer, whose own vtable is `sys.vt`), 0 (the early-out), or a pointer to a second mock object; slot 74 (`call [edi+0x128]`, THREE stack
// arguments, RET 0xC; reached on `sys.vt` or on the second object's vtable) is a naked EAX pass-through that logs ECX, the arguments and its entry EAX. 0x004206E0 (RegisterZMsg, __thiscall, RET 0x10, four
// stack arguments) is a normal mock whose full-EAX result becomes the first argument of slot 74 and its entry EAX. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHitmanActionAttachBomb_NotifyActors.cpp"

namespace {
uint8_t* g_other = nullptr;
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H144(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_other));
    }
}
__declspec(naked) void M144() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        push 144
                                        call H144
                                        add  esp, 20
                                        ret  8 } }
uint32_t __cdecl H74(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(id, self, a1, a2, a3, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M74() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push eax
                                       push ecx
                                       push 74
                                       call H74
                                       add  esp, 24
                                       ret  12 } }
} // namespace

LAB_TEST(0x00523020, 91, ZHitmanActionAttachBomb_NotifyActors) {
    typedef uint32_t(__stdcall * Fn)();
    const Fn original = (Fn)0x00523020;
    lab::MockVT hvt, ovt;
    hvt.set(144, (void*)&M144);
    ovt.set(74, (void*)&M74);
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0052306A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t holder[0x20];
    alignas(16) uint8_t other[0x20];
    g_other = other;
    sys.vt.set(74, (void*)&M74);
    lab::Scene sc;
    sc.add(holder, sizeof holder);
    sc.add(other, sizeof other);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, other, sizeof other);
        sys.fill(c.rng);
        lab::putp(holder, 0, hvt.slot);
        lab::putp(other, 0, ovt.slot);
        lab::putp(sys.engine, 0xAD8, holder);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZHitmanActionAttachBomb_NotifyActors(nullptr, nullptr); });
    }
}
