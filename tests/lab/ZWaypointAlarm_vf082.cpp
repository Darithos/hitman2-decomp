// Differential test: ZWaypointAlarm_vf082 (0x00510160) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; engine object = sys.engine, whose +0xAD8 holds the
// "world" object `wobj`). The direct callee 0x005BBFA0 (__thiscall, 2 stack args) is mocked with a Lab v2 call mock; every virtual method is a mock:
//   world slot 144 (2 args) and slot 158 (4 args): NAKED mocks that, like real callees may, sometimes return WITHOUT writing EAX (their entry EAX = the sysinterface pointer comes back and
//     becomes `esi`, a stand-in "object" whose vtable is the sysinterface's own mock vtable); otherwise 0 (slot 144 only), or one of two mock objects;
//   esi slots 82, 67 (MockU32) and slot 128 (naked, may return its entry EAX = the vtable pointer of esi): the call the function returns the result of. The full EAX is compared.
// The two address-of arguments (0x0068E2AC, 0x00685398) are logged by value of the pointer.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZWaypointAlarm_vf082.cpp"

namespace {
typedef uint32_t U;
uint8_t* g_ea = nullptr;
uint8_t* g_eb = nullptr;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
// The slot-144 mock may re-point g_pSysInterface at a SECOND sysinterface (half of the time): the function must re-read it for its second use (the reset to the first one is done every case).
void maybeRepoint() { if (lab::ret32() & 1) g_sc->globalPtr(0x006A8C64, g_sys2->blk, 0); }

uint32_t __cdecl H144(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2) {
    lab::rec(id, ecxv, a1, a2);
    maybeRepoint();
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return 0;                                            // not found: the create path runs
        case 2: case 6: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_ea));
        case 3: case 7: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_eb));
        default: return eaxIn;                                               // returns without writing EAX
    }
}
__declspec(naked) void M144() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 144
        push eax
        push ecx
        call H144
        add  esp, 20
        ret  8
    }
}
uint32_t __cdecl H158(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(id, ecxv, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: case 3: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_ea));
        case 1: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_eb));
        default: return eaxIn;
    }
}
__declspec(naked) void M158() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push 158
        push eax
        push ecx
        call H158
        add  esp, 28
        ret  16
    }
}
uint32_t __cdecl H128(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, ecxv, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M128() {
    __asm {
        push dword ptr [esp + 4]
        push 128
        push eax
        push ecx
        call H128
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00510160, 139, ZWaypointAlarm_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00510160;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, U, U>::fn);
    cm.sites({0x005101C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT wvt, evt;
    wvt.set(144, (void*)&M144);
    wvt.set(158, (void*)&M158);
    evt.set(82, (void*)&lab::MockU32<82>::fn);
    evt.set(67, (void*)&lab::MockU32<67, U, U, U, U>::fn);
    evt.set(128, (void*)&M128);
    alignas(16) uint8_t self[0x40], wobj[0x40], ea[0x40], eb[0x40];
    g_ea = ea;
    g_eb = eb;
    alignas(16) uint8_t wobj2[0x40];
    lab::SysIf sys, sys2;
    for (lab::SysIf* s : {&sys, &sys2}) {                          // esi can be a sysinterface itself (a leaked entry EAX): it needs the same three methods
        s->vt.set(82, (void*)&lab::MockU32<82>::fn);
        s->vt.set(67, (void*)&lab::MockU32<67, U, U, U, U>::fn);
        s->vt.set(128, (void*)&M128);
    }
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = &sys2;
    sc.add(self, sizeof self);
    sc.add(wobj, sizeof wobj);
    sc.add(wobj2, sizeof wobj2);
    sc.add(ea, sizeof ea);
    sc.add(eb, sizeof eb);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, wobj, sizeof wobj);
        lab::fill(c.rng, wobj2, sizeof wobj2);
        lab::fill(c.rng, ea, sizeof ea);
        lab::fill(c.rng, eb, sizeof eb);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                        // reset: a mock of the previous case may have re-pointed it
        lab::putp(wobj, 0, wvt.slot);
        lab::putp(wobj2, 0, wvt.slot);
        lab::putp(ea, 0, evt.slot);
        lab::putp(eb, 0, evt.slot);
        lab::putp(sys.engine, 0xAD8, wobj);
        lab::putp(sys2.engine, 0xAD8, wobj2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWaypointAlarm_vf082(self, nullptr); });
    }
}
