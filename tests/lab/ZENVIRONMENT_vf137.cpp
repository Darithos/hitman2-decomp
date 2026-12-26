// Differential test: ZENVIRONMENT_vf137 (0x0043A3C0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h) whose +0x18A0 points at a block whose +0x18
// points at a mock object `obj` (vtable slots 25 and 33: they get this->0x08->0x68 and the address of the 36-byte local; slot 25 fills the whole local, slot 33 logs all of it).
// Slot 131 of `this` (the LAST call, whose result is EAX) is a naked mock that sometimes returns its ENTRY EAX unchanged or writes only AL (callee-EAX): the reimplementation must preload
// EAX with the vtable pointer like the original.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZENVIRONMENT_vf137.cpp"

namespace {
uint32_t __fastcall M25(void* self, void*, uint32_t v, uint32_t* local) {          // __thiscall, 2 stack args: the callee fills all 36 bytes
    lab::rec(25, self, v);
    for (int i = 0; i < 9; ++i) local[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M33(void* self, void*, uint32_t v, const uint32_t* local) {      // __thiscall, 2 stack args: logs the 36 bytes by value
    lab::rec(33, self, v);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(local[i]);
    return lab::ret32();
}
uint32_t __cdecl H131(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(131, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFF);   // writes only AL
    return lab::ret32();
}
__declspec(naked) void M131() {                                    // __thiscall(ecx, 1 stack arg), RET 4: H131(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H131
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043A3C0, 108, ZENVIRONMENT_vf137) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043A3C0;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(139, (void*)&lab::MockU32<139>::fn);
    vtSelf.set(131, (void*)&M131);
    vtObj.set(25, (void*)&M25);
    vtObj.set(33, (void*)&M33);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t sub[0x100];                                // this->0x08
    alignas(16) uint8_t mid[0x40];                                 // sys->0x18A0
    alignas(16) uint8_t obj[0x40];                                 // mid->0x18
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(mid, sizeof mid);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, mid, sizeof mid);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x08, sub);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(mid, 0x18, obj);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, mid);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZENVIRONMENT_vf137(self, nullptr, a1); });
    }
}
