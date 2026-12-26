// Differential test: ZLNKOBJ_vf155 (0x0047ECD0) against the original code. EAX = a full dword (this+0x64, this+0x68 or 0), compared in full.
//  * the objects at this+0x5C / this+0x60 are mock blocks whose slot 5 (+0x14, one stack arg) returns AL = 0/1 with RANDOM junk in bits 8..31 (only AL may be tested); this+0x60 is
//    null a quarter of the time (the original skips it);
//  * this slot 113 (+0x1C4, stack args: &ZString local, 1) fills the WHOLE 0x80-byte string local (R2) with scripted dwords and returns either the out pointer (what the real
//    0x0043C550 does) or a random value: the result is ECX of 0x005B3060, so passing anything else shows up;
//  * 0x005B3060 (thiscall, no args) and 0x005B28D0 (ZString dtor, thiscall, no args) are direct-call mocks logging ECX; a stack address is replaced by a hash of the object's bytes
//    (the frames of the original and of ours differ).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf155.cpp"

namespace {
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

LAB_TEST(0x0047ECD0, 160, ZLNKOBJ_vf155) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047ECD0;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0047ED3C, 0x0047ED50});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtSelf, vtA, vtB;
    vtSelf.set(113, (void*)&V113);
    vtA.set(5, (void*)&lab::MockBool<5, uint32_t>::fn);
    vtB.set(5, (void*)&lab::MockBool<6, uint32_t>::fn);          // distinct slot id in the log: tells the two receivers apart
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t oa[0x40];
    alignas(16) uint8_t ob[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oa, sizeof oa);
    sc.add(ob, sizeof ob);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oa, sizeof oa);
        lab::fill(c.rng, ob, sizeof ob);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(oa, 0, vtA.slot);
        lab::putp(ob, 0, vtB.slot);
        lab::putp(self, 0x5C, oa);
        lab::putp(self, 0x60, c.rng.below(4) == 0 ? nullptr : static_cast<void*>(ob));
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZLNKOBJ_vf155(self, nullptr, a1); });
    }
}
