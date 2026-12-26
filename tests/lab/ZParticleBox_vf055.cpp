// Differential test: ZParticleBox_vf055 (0x0044ACD0) against the original code. Lab v2:
//   * the direct call 0x0044A940 (__thiscall(this), no stack args, plain RET) is mocked (tests/lab/callmock.h); the mock rewrites this+0x38 / this+0x54 (the original reads them AFTER the
//     call) and may switch the vtable of `obj` between two mock tables (the original re-reads the vtable AFTER the call: slot 98 must come from the new table);
//   * obj.vf88(0, a3, a4, this->0x8 + 0x40) is a vtable mock (RET 0x10) that may switch the vtable of obj and the this->0x8 pointer (the original never re-reads this->0x8);
//   * obj.vf98(w38, a3, a4, &v, 0x501502F9, w54) is a NAKED vtable mock (RET 0x18): it logs the 12-byte local by value (must be zeros), writes the whole 12 bytes (R2: the original's
//     frame region), and half of the time returns WITHOUT writing EAX (pass-through: the original then returns its EAX at the call, this->0x38), otherwise a full random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleBox_vf055.cpp"

namespace {
lab::MockVT* g_vtA = nullptr;
lab::MockVT* g_vtB = nullptr;
uint8_t* g_obj = nullptr;
uint8_t* g_self = nullptr;
uint8_t* g_ownerA = nullptr;
uint8_t* g_ownerB = nullptr;

void SwitchVt() { lab::putp(g_obj, 0, (lab::ret32() & 1) ? g_vtB->slot : g_vtA->slot); }

template <unsigned LOG> uint32_t __fastcall Mock88(void* self, void*, uint32_t zero, uint32_t a3, uint32_t a4, const void* mat) {
    lab::rec(LOG, self, zero, a3, a4, mat);
    if (lab::ret32() & 1) SwitchVt();                                       // the vtable of obj may change during the call
    if (lab::ret32() & 1) lab::putp(g_self, 8, (lab::ret32() & 1) ? g_ownerB : g_ownerA);   // this->0x8 must not be read again
    return lab::ret32();
}
uint32_t __fastcall Mock44A940(void* self, void*) {
    lab::rec(0x0044A940, self);
    lab::put32(self, 0x38, lab::ret32());                                    // re-read by the original after this call
    lab::put32(self, 0x54, lab::ret32());
    if (lab::ret32() & 1) SwitchVt();
    return lab::ret32();
}
uint32_t __cdecl H98(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    // a[0..5] = the six stack args of the call: w38, a3, a4, &v, tag, w54
    uint32_t* const v = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[3]));
    const bool isB = lab::get32(ecxv, 0) == reinterpret_cast<uintptr_t>(g_vtB->slot);
    lab::rec(isB ? 0x1098u : 98u, ecxv, a[0], a[1], a[2], a[4], a[5], v[0], v[1], v[2]);   // the local by value: its address is a stack address and differs
    v[0] = lab::ret32();                                                     // the callee may write the whole 12-byte region
    v[1] = lab::ret32();
    v[2] = lab::ret32();
    const uint32_t k = lab::ret32();
    const uint32_t r = lab::ret32();
    if (k & 1) return eaxIn;                                                 // returns without writing EAX: the caller's EAX comes back
    return r;
}
__declspec(naked) void M98() {                                               // __thiscall, 6 stack args, RET 0x18; calls H98(ecx, eax, &args) and returns its result
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H98
        add  esp, 12
        ret  24
    }
}
} // namespace

LAB_TEST(0x0044ACD0, 113, ZParticleBox_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);    // RET 0x10; EAX = the EAX of the slot-98 call
    const Fn original = (Fn)0x0044ACD0;
    lab::MockVT vtA, vtB;
    vtA.set(88, (void*)&Mock88<88>);
    vtB.set(88, (void*)&Mock88<0x1088>);
    vtA.set(98, (void*)&M98);
    vtB.set(98, (void*)&M98);
    g_vtA = &vtA;
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x0044A940, (void*)&Mock44A940);
    cm.sites({0x0044ACFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], ownerA[0x80], ownerB[0x80], obj[0x40];
    g_obj = obj;
    g_self = self;
    g_ownerA = ownerA;
    g_ownerB = ownerB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ownerA, sizeof ownerA);
    sc.add(ownerB, sizeof ownerB);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ownerA, sizeof ownerA);
        lab::fill(c.rng, ownerB, sizeof ownerB);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x8, c.rng.coin() ? ownerA : ownerB);
        lab::putp(obj, 0, c.rng.coin() ? vtA.slot : vtB.slot);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a2, a3, a4); }, [&] { return h2::impl::ZParticleBox_vf055(self, nullptr, obj, a2, a3, a4); });
    }
    g_vtA = g_vtB = nullptr;
    g_obj = g_self = g_ownerA = g_ownerB = nullptr;
}
