// Differential test: CGfxHandlerHitman2_vf180 (0x00533C10) against the original code. Lab v2: the two direct callees are mocked, every virtual slot is a mock in ONE mock vtable `vt`
// that every object points to (self, the group argument, the created objects, the EDI object):
//   slot 159  naked __thiscall(5 stack args) RET 0x14 on the GROUP argument: the call the function returns the result of. Like the real slot-159 methods (ZGEOM's is a bare `ret`), it
//             sometimes returns WITHOUT writing EAX, i.e. it hands back its entry EAX = the vtable pointer of the group (the original did `mov eax,[ecx]` right before the call);
//             else 0 (the null path) or one of two created objects. The full 32-bit EAX is compared. The vtable pointer is a valid "object" too: slot 0 of `vt` points back at `vt`,
//             so the rest of the function can run on it.
//   slot 175  this.vf175(esi, a2) -> one of two EDI objects;  slots 146 / 143 on the EDI object;  187, 82, 83, 180 on the created object: MockU32 (log + random EAX)
//   0x00534240  __thiscall(esi+0xB4, a5, a6, a7) RET 12   scribbles the 3 dwords after +0xB4+0 like the real callee (stores a1..a3 at +4/+8/+0xC);   0x005BBFA0  __thiscall(*(esi+8), 0x800000, 0) RET 8
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CGfxHandlerHitman2_vf180.cpp"

namespace {
lab::MockVT* g_vt = nullptr;
uint8_t* g_obj1[2];                         // created objects
uint8_t* g_obj2[2];                         // EDI objects

uint32_t __cdecl H159(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(159, ecxv, a1, a2, a3, a4, a5);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return 0;                                              // creation failed
        case 2: case 3: return eaxIn;                                          // returns without writing EAX: the vtable pointer comes back
        case 4: return (eaxIn & 0xFFFFFF00u) | (eaxIn & 0xFFu);               // only AL written (same value): equal to the entry EAX
        default: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_obj1[(r >> 3) & 1]));
    }
}
__declspec(naked) void M159() {             // __thiscall, 5 stack arguments, RET 20; calls H159(ecx, eax, a1..a5) and returns its result in EAX
    __asm {
        push dword ptr [esp + 20]           // a5
        push dword ptr [esp + 20]           // a4
        push dword ptr [esp + 20]           // a3
        push dword ptr [esp + 20]           // a2
        push dword ptr [esp + 20]           // a1
        push eax
        push ecx
        call H159
        add  esp, 28
        ret  20
    }
}
uint32_t __fastcall Slot175(void* self, void*, uint32_t esi, uint32_t a2) {
    lab::rec(175, self, esi, a2);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_obj2[lab::ret32() & 1]));
}
uint32_t __fastcall Mock534240(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x00534240, self, a, b, c3);
    lab::put32(self, 4, lab::ret32());
    lab::put32(self, 8, lab::ret32());
    lab::put32(self, 12, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00533C10, 185, CGfxHandlerHitman2_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);       // RET 0x1C: group + 6 more
    const Fn original = (Fn)0x00533C10;
    typedef uint32_t U;
    lab::MockVT vt;
    g_vt = &vt;
    vt.set(0, (void*)vt.slot);                                                  // the vtable pointer, used as an object, is its own vtable
    vt.set(159, (void*)&M159);
    vt.set(175, (void*)&Slot175);
    vt.set(146, (void*)&lab::MockU32<146, U>::fn);
    vt.set(143, (void*)&lab::MockU32<143, U>::fn);
    vt.set(187, (void*)&lab::MockU32<187, U>::fn);
    vt.set(82,  (void*)&lab::MockU32<82>::fn);
    vt.set(83,  (void*)&lab::MockU32<83>::fn);
    vt.set(180, (void*)&lab::MockU32<180, U>::fn);
    lab::CallMocks cm;
    cm.mock(0x00534240, (void*)&Mock534240);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, U, U>::fn);
    cm.sites({0x00533C70, 0x00533C98});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0xB0], group[0x40], obj1a[0xD0], obj1b[0xD0], obj2a[0x40], obj2b[0x40];
    g_obj1[0] = obj1a; g_obj1[1] = obj1b;
    g_obj2[0] = obj2a; g_obj2[1] = obj2b;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(group, sizeof group);
    sc.add(obj1a, sizeof obj1a);
    sc.add(obj1b, sizeof obj1b);
    sc.add(obj2a, sizeof obj2a);
    sc.add(obj2b, sizeof obj2b);
    sc.add(vt.slot, sizeof vt.slot);                                            // the leak case treats the vtable itself as the created object: the 0x534240 mock scribbles into it
    for (int i = 0; i < 6000; ++i) {
        uint8_t* const objs[] = {self, group, obj1a, obj1b, obj2a, obj2b};
        for (uint8_t* o : objs) { lab::fill(c.rng, o, o == self ? sizeof self : o == group ? sizeof group : (o == obj1a || o == obj1b) ? sizeof obj1a : sizeof obj2a); lab::putp(o, 0, vt.slot); }
        U a[7];
        for (U& x : a) x = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, group, a[1], a[2], a[3], a[4], a[5], a[6]); },
                  [&] { return h2::impl::CGfxHandlerHitman2_vf180(self, nullptr, group, a[1], a[2], a[3], a[4], a[5], a[6]); });
    }
}
