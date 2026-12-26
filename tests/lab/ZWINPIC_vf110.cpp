// Differential test: ZWINPIC_vf110 (0x004C4600) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0 points at a holder block whose +0x18 is the
// allocator object `alloc` (mock vtable `avt`).
// Lab v2 call mocks: 0x004B9410 (__thiscall, 1 arg), 0x005C0240 (__thiscall(stream, &n, 1): writes a scripted dword through the pointer about half of the time and otherwise leaves it, so the
// original's `mov [esp+0x14],0` initialisation is observable; the pointer itself is a stack address and is not logged), 0x004C46A0 (__thiscall, no args) and 0x005BF900 (NAKED: like the real callee
// it sometimes returns without writing EAX but AL: (entry EAX & 0xFFFFFF00) | 0xFF).
// Virtual methods: alloc slot 3 (NAKED, 1 arg: returns one of two record blocks or, sometimes, its ENTRY EAX = the vtable pointer, so the record is the vtable array itself: slot 0 and the slot at
// 4 + 40*c1 hold the two counts), this slot 131 (MockU32), this slot 138 (NAKED, sometimes returns its entry EAX = the vtable pointer of this). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINPIC_vf110.cpp"

namespace {
typedef uint32_t U;
uint8_t* g_rec[2];

uint32_t __fastcall M5C0240(void* stream, void*, uint32_t* out, U one) {
    lab::rec(0x005C0240, stream, one);
    const U r = lab::ret32();
    if (r & 1) *out = lab::ret32();                                // else *out stays as the function initialised it (0)
    return lab::ret32();
}
uint32_t __cdecl H3(void* ecxv, U eaxIn, U id, U a1) {
    lab::rec(id, ecxv, a1);
    const U r = lab::ret32();
    switch (r & 3) {
        case 0: return static_cast<U>(reinterpret_cast<uintptr_t>(g_rec[0]));
        case 1: return static_cast<U>(reinterpret_cast<uintptr_t>(g_rec[1]));
        default: return eaxIn;                                     // returns without writing EAX: the vtable pointer comes back
    }
}
__declspec(naked) void M3() {                                      // __thiscall, 1 stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push 3
        push eax
        push ecx
        call H3
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl H138(void* ecxv, U eaxIn, U id) {
    lab::rec(id, ecxv);
    const U r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M138() {                                    // __thiscall, no stack args, plain RET
    __asm {
        push 138
        push eax
        push ecx
        call H138
        add  esp, 12
        ret
    }
}
uint32_t __cdecl H5BF900(void* ecxv, U eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const U r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;               // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004C4600, 150, ZWINPIC_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C4600;
    lab::MockVT avt, svt;
    avt.set(3, (void*)&M3);
    svt.set(131, (void*)&lab::MockU32<131>::fn);
    svt.set(138, (void*)&M138);
    lab::CallMocks cm;
    cm.mock(0x004B9410, (void*)&lab::MockU32<0x004B9410, void*>::fn);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x004C46A0, (void*)&lab::MockU32<0x004C46A0>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004C4609, 0x004C461F, 0x004C466A, 0x004C468C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], stream[0x40], holder[0x40], alloc[0x40], rec0[0x200], rec1[0x200];
    g_rec[0] = rec0; g_rec[1] = rec1;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(holder, sizeof holder);
    sc.add(alloc, sizeof alloc);
    sc.add(rec0, sizeof rec0);
    sc.add(rec1, sizeof rec1);
    sc.add(avt.slot, sizeof avt.slot);                             // the leak case uses the vtable array itself as the record
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, rec0, sizeof rec0);
        lab::fill(c.rng, rec1, sizeof rec1);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(holder, 0x18, alloc);
        lab::putp(sys.blk, 0x18A0, holder);
        // record layout: [0] = c1 (count of 40-byte entries), [4 + 40*c1] = c2. Small counts only (the pointers computed from them are only logged / stored).
        for (uint8_t* rec : {rec0, rec1}) {
            const uint32_t c1 = c.rng.below(4), c2 = c.rng.below(5);
            lab::put32(rec, 0, c1);
            lab::put32(rec, 4 + 40 * c1, c2);
        }
        {                                                          // the vtable array as a record: slot[0] = c1, slot[1 + 10*c1] = c2 (slot 3 stays the mock: 1 + 10*c1 != 3)
            const uint32_t c1 = c.rng.below(4), c2 = c.rng.below(5);
            avt.set(0, reinterpret_cast<void*>(static_cast<uintptr_t>(c1)));
            avt.set(1 + 10 * c1, reinterpret_cast<void*>(static_cast<uintptr_t>(c2)));
            avt.set(3, (void*)&M3);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINPIC_vf110(self, nullptr, stream); });
    }
}
