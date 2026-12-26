// Differential test: ZWINOBJ_vf128 (0x004B9D70) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0 points at a holder block whose +0x18 is the allocator
// object `alloc` (mock vtable `avt`). Lab v2 call mock: 0x004B9C30 (a CDECL mock, ECX unused: returns 0 or one of two window objects).
// The window objects (vtable `evt`): slot 18 and slot 20 write the whole 12-byte local the function passes (loc[0] == 0 in one case of four after slot 20 = the "no result" path), slot 17 logs its
// three dwords BY VALUE, slot 20 is NAKED and, like real callees may, sometimes returns WITHOUT writing EAX: its entry EAX = the ADDRESS OF THE LOCAL comes back (EDI = &loc: returned, and passed to
// the allocator). Stack addresses differ between the two runs, so the mock records the pointer it was given and normalises it: arguments equal to it are logged as a marker and a return value equal
// to it is mapped to the same marker.
// alloc slot 3 (NAKED, 1 arg): returns one of two record blocks or, sometimes, its ENTRY EAX = its vtable pointer (the record is then the vtable array itself: the writes at +0..+0x27 stay clear of slot 3
// and are compared through the Scene); alloc slot 56 (NAKED, 3 args) sometimes returns its entry EAX (= a1). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf128.cpp"

namespace {
typedef uint32_t U;
uint8_t* g_w[2];
uint8_t* g_rec[2];
uint32_t* g_loc = nullptr;                                         // the pointer the last slot-18 / slot-20 call received (the function's local)
const U kLocMarker = 0x10C10C10u;

U norm(U v) { return (g_loc && v == static_cast<U>(reinterpret_cast<uintptr_t>(g_loc))) ? kLocMarker : v; }

uint32_t __cdecl M4B9C30() {
    lab::rec(0x004B9C30, nullptr);
    const U r = lab::ret32();
    if ((r & 3) == 0) return 0;
    return static_cast<U>(reinterpret_cast<uintptr_t>(g_w[(r >> 2) & 1]));
}
uint32_t __fastcall M18(void* self, void*, uint32_t* loc) {
    lab::rec(18, self);
    g_loc = loc;
    for (int i = 0; i < 3; ++i) loc[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M17(void* self, void*, uint32_t* loc) {
    lab::rec(17, self, loc[0], loc[1], loc[2]);
    return lab::ret32();
}
uint32_t __cdecl H20(void* ecxv, U eaxIn, U id, uint32_t* loc) {
    lab::rec(id, ecxv);
    g_loc = loc;
    const U z = lab::ret32();
    loc[0] = (z & 3) == 0 ? 0u : (lab::ret32() | 1u);              // zero: the "no result" path
    loc[1] = lab::ret32();
    loc[2] = lab::ret32();
    const U r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX: &loc comes back
    return lab::ret32();
}
__declspec(naked) void M20() {
    __asm {
        push dword ptr [esp + 4]
        push 20
        push eax
        push ecx
        call H20
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl H3(void* ecxv, U eaxIn, U id, U a1) {
    lab::rec(id, ecxv, norm(a1));
    const U r = lab::ret32();
    switch (r & 3) {
        case 0: return static_cast<U>(reinterpret_cast<uintptr_t>(g_rec[0]));
        case 1: return static_cast<U>(reinterpret_cast<uintptr_t>(g_rec[1]));
        default: return eaxIn;                                     // the vtable pointer comes back: the record is the vtable array
    }
}
__declspec(naked) void M3() {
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
uint32_t __cdecl H56(void* ecxv, U eaxIn, U id, U a1, U a2, U a3) {
    lab::rec(id, ecxv, a1, a2, a3);
    const U r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M56() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push 56
        push eax
        push ecx
        call H56
        add  esp, 24
        ret  12
    }
}
} // namespace

LAB_TEST(0x004B9D70, 198, ZWINOBJ_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*, U, U, U);
    const Fn original = (Fn)0x004B9D70;
    lab::MockVT evt, avt;
    evt.set(18, (void*)&M18);
    evt.set(17, (void*)&M17);
    evt.set(20, (void*)&M20);
    avt.set(3, (void*)&M3);
    avt.set(56, (void*)&M56);
    lab::CallMocks cm;
    cm.mock(0x004B9C30, (void*)&M4B9C30);
    cm.sites({0x004B9D75});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t holder[0x40], alloc[0x40], w0[0x40], w1[0x40], rec0[0x30], rec1[0x30], self[0x10];
    g_w[0] = w0; g_w[1] = w1;
    g_rec[0] = rec0; g_rec[1] = rec1;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(holder, sizeof holder);
    sc.add(alloc, sizeof alloc);
    sc.add(w0, sizeof w0);
    sc.add(w1, sizeof w1);
    sc.add(rec0, sizeof rec0);
    sc.add(rec1, sizeof rec1);
    sc.add(avt.slot, sizeof avt.slot);                             // the leak case uses the vtable array itself as the record
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, w0, sizeof w0);
        lab::fill(c.rng, w1, sizeof w1);
        lab::fill(c.rng, rec0, sizeof rec0);
        lab::fill(c.rng, rec1, sizeof rec1);
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(w0, 0, evt.slot);
        lab::putp(w1, 0, evt.slot);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(holder, 0x18, alloc);
        lab::putp(sys.blk, 0x18A0, holder);
        const U a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_loc = nullptr; const U r = original(self, a1, a2, a3); return norm(r); },
                  [&] { g_loc = nullptr; const U r = h2::impl::ZWINOBJ_vf128(self, nullptr, a1, a2, a3); return norm(r); });
    }
    g_loc = nullptr;
}
