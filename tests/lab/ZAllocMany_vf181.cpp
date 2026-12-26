// Differential test: ZAllocMany_vf181 (0x00460640) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, sysif.h).
//   Paths driven: this->0x7C > sys->0x38 (signed, with equal / +1 / negative values); state this->0x78 == 0 (vf23, vf11, vf115 -> tail jump to 0x004604C0 when AL != 0; AL == 0
//   with junk upper bits returns the vf115 result), == 1 (null object -> 0; vf127 with EAX = 0 at the call) and other values (returns state - 1).
//   Mocks: this vtable slot 23 (2 args, RET 8); the object (this+0x6E, an UNALIGNED pointer) vtable slots 11 (no args), 115 (+0x1CC) and 127 (+0x1FC), the last two NAKED pass-throughs with
//   one stack argument that return their ENTRY EAX unchanged some of the time (EAX = vtable pointer for 115, 0 for 127); the tail target 0x004604C0 (site 0x0046069A, RET 0)
//   is a naked pass-through returning its entry EAX (= the vf115 result) half of the time.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf181.cpp"

namespace {
uint32_t __cdecl H115(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(115u, self, a0);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return lab::ret32() & 0xFFFFFF00u;          // AL == 0, junk above
        case 2: return lab::ret32() | 1u;
        default: return lab::ret32();
    }
}
__declspec(naked) void Mock115() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H127(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(127u, self, a0);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock127() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H127
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H4604C0(void* self, uint32_t eaxIn) {
    lab::rec(0x004604C0u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M4604C0() {
    __asm {
        push eax
        push ecx
        call H4604C0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00460640, 95, ZAllocMany_vf181) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00460640;
    lab::CallMocks cm;
    cm.mock(0x004604C0, (void*)&M4604C0);
    cm.sites({0x0046069A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, ovt;
    vt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    ovt.set(11, (void*)&lab::MockU32<11>::fn);
    ovt.set(115, (void*)&Mock115);
    ovt.set(127, (void*)&Mock127);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(obj, 0, ovt.slot);
        const uint32_t lim = c.rng.u32();
        lab::put32(sys.blk, 0x38, lim);
        uint32_t a;
        switch (i % 5) {
            case 0: a = lim; break;                                 // equal: not greater
            case 1: a = lim + 1; break;                             // greater (signed; wraps for lim = 0x7FFFFFFF)
            case 2: a = lim - 1; break;
            case 3: a = 0x80000000u | c.rng.u32(); break;           // negative
            default: a = c.rng.u32() & 0x7FFFFFFFu; break;
        }
        lab::put32(self, 0x7C, a);
        if (i % 11 == 0) lab::put32(sys.blk, 0x38, 0x7FFFFFFFu);    // nothing exceeds it except itself: forces the state machine
        static const uint32_t states[] = {0, 1, 2, 0xFFFFFFFFu, 3, 0, 1, 0x80000000u};
        lab::put32(self, 0x78, (c.rng.u32() & 3) ? states[c.rng.u32() % 8] : c.rng.u32());
        if (i % 7 == 3) lab::put32(self, 0x6E, 0);                  // null object (state 1 -> 0; states 0 would crash the original: skip those)
        else lab::putp(self, 0x6E, obj);
        if (i % 7 == 3 && lab::get32(self, 0x78) == 0) lab::put32(self, 0x78, 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAllocMany_vf181(self, nullptr); });
    }
}
