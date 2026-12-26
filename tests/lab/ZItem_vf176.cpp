// Differential test: ZItem_vf176 (0x004741B0) against the original code. EAX = the OLD value of this+0x60 (compared in full).
// Direct calls mocked (callmock.h) and virtual slots through MockVT tables:
//  * 0x00424330 (GeomRefToPtr, thiscall, 1 stack arg): logs ECX (= the engine object from g_pSysInterface+0x98) and the argument; returns 0 or one of two mock geometry objects;
//  * geometry objects: slot 115 (1 arg 0x1007D3): FULL random EAX whose AL is zero half of the time (only AL may be tested); slot 127 (1 arg): result unused;
//  * this: slot 113 (args &zs, 1): writes the WHOLE 0x80-byte ZString local with scripted dwords (R2) and returns either that local or a block pointer; slot 171 (args 0, 0): logs this+0x60
//    (the store of the new reference has to precede the call);
//  * 0x005B3060 / 0x005B28D0 (ZString helpers on the local): log a HASH of the local's bytes (not its stack address) so passing the wrong object shows up;
//  * list at this+0x6C (vtable slots 18, 20, 3): slot 18 (&it) initialises the 12-byte iterator with scripted dwords, slot 20 (&it) logs the iterator, rewrites it (it[0] == 0 ends the loop
//    in about a third of the calls) and returns a FULL random EAX, which the original pushes as the argument of the next 0x00424330 call; slot 3 has no arguments.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block, +0x98 = engine object (tests/lab/sysif.h). The MSVC 6 exception frame (fs:[0]) is not reproduced.
// The original dereferences this+0x6C unchecked (null cannot be driven: page 0 is not mappable).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf176.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t hashZs(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x80; i += 4) h = (h ^ lab::get32(p, i)) * 16777619u;
    return h;
}
void* g_objA = nullptr;
void* g_objB = nullptr;
void* g_pad = nullptr;
void* __fastcall M424330(void* ecx, void*, uint32_t ref) {
    lab::rec(0x00424330, ecx, ref);
    switch (lab::ret32() & 3) {
        case 0: return nullptr;
        case 1: return g_objA;
        case 2: return g_objB;
        default: return g_objA;
    }
}
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    return (r & 2) ? (r & 0xFFFFFF00u) : (r | 1u);              // AL zero / non-zero, bits 8..31 random
}
uint32_t __fastcall M113(void* self, void*, void* zs, uint32_t one) {
    lab::rec(113, self, one);
    for (size_t k = 0; k < 0x80; k += 4) lab::put32(zs, k, lab::ret32());
    return (lab::ret32() & 1) ? lab::u32Of(zs) : lab::u32Of(g_pad);
}
uint32_t __fastcall M171(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(171, self, a, b);
    lab::g_env.log.push_back(lab::get32(self, 0x60));
    return lab::ret32();
}
uint32_t __fastcall M5B3060(void* ecx, void*) {
    lab::rec(0x005B3060, nullptr);
    if (onStack(ecx)) { lab::g_env.log.push_back(0x57AC0000u); lab::g_env.log.push_back(hashZs(ecx)); }
    else lab::g_env.log.push_back(lab::u32Of(ecx));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* ecx, void*) {
    lab::rec(0x005B28D0, nullptr);
    lab::g_env.log.push_back(hashZs(ecx));
    return lab::ret32();
}
uint32_t __fastcall M18(void* self, void*, void* it) {
    lab::rec(18, self);
    for (size_t k = 0; k < 12; k += 4) lab::put32(it, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* it) {
    lab::rec(20, self);
    for (size_t k = 0; k < 12; k += 4) lab::g_env.log.push_back(lab::get32(it, k));
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004741B0, 316, ZItem_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004741B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x004741EA, 0x00474214, 0x0047423B, 0x0047424F, 0x0047428D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x100], lst[0x40], objA[0x40], objB[0x40], pad[0x40];
    lab::MockVT vtSelf, vtList, vtGeom;
    vtSelf.set(113, (void*)&M113);
    vtSelf.set(171, (void*)&M171);
    vtList.set(18, (void*)&M18);
    vtList.set(20, (void*)&M20);
    vtList.set(3, (void*)&lab::MockU32<3>::fn);
    vtGeom.set(115, (void*)&M115);
    vtGeom.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    g_objA = objA; g_objB = objB; g_pad = pad;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lst, sizeof lst);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(pad, sizeof pad);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, pad, sizeof pad);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x6C, lst);
        lab::putp(lst, 0, vtList.slot);
        lab::putp(objA, 0, vtGeom.slot);
        lab::putp(objB, 0, vtGeom.slot);
        const uint32_t ref = (c.rng.u32() & 3) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZItem_vf176(self, nullptr, ref); });
    }
}
