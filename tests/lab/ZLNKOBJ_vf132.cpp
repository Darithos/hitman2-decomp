// Differential test: ZLNKOBJ_vf132 (0x0047ED70) against the original code. EAX = the result of this.vf133, compared in full (32 bits).
//  * this slot 130 (+0x208, one stack arg) returns zero about half of the time, else a random non-zero dword (the full EAX is passed on as the first argument of slot 133);
//  * this slot 113 (+0x1C4, stack args: &ZString local, 1) fills the WHOLE 0x80-byte string local (R2) with scripted dwords and returns either the out pointer (what the real
//    0x0043C550 does) or a random value: the result is ECX of 0x005B3060, so passing anything else shows up;
//  * this slot 133 (+0x214, FIVE stack args) logs all of them (the constant 0x3F800000 included) and returns a random dword;
//  * 0x005B3060 (thiscall, no args) and 0x005B28D0 (ZString dtor, thiscall, no args) are direct-call mocks logging ECX; a stack address is replaced by a hash of the object's bytes
//    (the frames of the original and of ours differ).
// The vtable pointer of `this` is swapped by the slot-113 mock for a second table half of the time: the original re-reads the vtable before the slot-133 call (a version that cached
// the vtable pointer from before the string block would log slot 133 instead of 0x1133). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf132.cpp"

namespace {
void* g_self = nullptr;
lab::MockVT* g_vtB = nullptr;
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n = 0x80) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t __fastcall V113(void* self, void*, void* str, uint32_t one) {
    lab::rec(113, self, one);
    fillObj(str, 0x80);
    if (lab::ret32() & 1) lab::putp(g_self, 0, g_vtB->slot);       // second vtable: the slot-133 call must read the vtable AFTER this call
    const uint32_t r = lab::ret32();
    return (r & 1) ? lab::u32Of(str) : (r | 2);
}
uint32_t __fastcall M5B3060(void* ecxv, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(ecxv);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047ED70, 171, ZLNKOBJ_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047ED70;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0047EDC1, 0x0047EDD5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtA, vtB;                                          // vtB: second table with its own slot-133 id
    vtA.set(113, (void*)&V113);
    vtA.set(130, (void*)&lab::MockZ<130, uint32_t>::fn);
    vtA.set(133, (void*)&lab::MockU32<133, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtB.set(113, (void*)&V113);
    vtB.set(130, (void*)&lab::MockZ<130, uint32_t>::fn);
    vtB.set(133, (void*)&lab::MockU32<0x1133, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // distinct log id: shows which table the call went through
    g_vtB = &vtB;
    alignas(16) uint8_t self[0x80];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtA.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { lab::putp(self, 0, vtA.slot); return original(self, a1, a2, a3, a4); },
                  [&] { lab::putp(self, 0, vtA.slot); return h2::impl::ZLNKOBJ_vf132(self, nullptr, a1, a2, a3, a4); });
    }
}
