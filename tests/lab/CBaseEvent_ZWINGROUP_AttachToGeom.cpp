// Differential test: CBaseEvent_ZWINGROUP_AttachToGeom (0x00548A10) against the original code. Global fixture: g_pSysInterface (0x006A8C64, pointer) via lab/sysif.h, with the object at
// sys+0x1704 given a mock vtable whose slot 5 is a NAKED mock: it logs ECX, the argument (0x00690BDC) and its entry EAX (= the g_pSysInterface pointer) and returns that EAX unchanged /
// with only AL replaced / random; so a reimplementation that does not enter the callee with the original's EAX fails. The full EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/ui/CBaseEvent_ZWINGROUP_AttachToGeom.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M5() {           // __thiscall, one stack argument popped by the callee
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 5
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00548A10, 22, CBaseEvent_ZWINGROUP_AttachToGeom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00548A10;
    lab::MockVT vt;
    vt.set(5, (void*)&M5);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.blk, 0x1704, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CBaseEvent_ZWINGROUP_AttachToGeom(self, nullptr); });
    }
}
