// Differential test: ZSelectNotify_FrameUpdate (0x004A1D90, __thiscall, no stack args, plain RET) against the original code. g_pSysInterface = the SysIf fixture.
// Objects: self (+0x6E -> owner, +0x72 ref, +0x76 word, +0x78 / +0x7E dwords), owner (+0x18 -> the list block), three geometry blocks (mock vtable: slot 115 = AL query,
// slot 67 = 4-arg message; +0x18 -> a list block or null) returned by the mocked 0x00424330 (GeomRefToPtr, RET 4; null a quarter of the time). List blocks share one mock vtable:
// slot 5 (no args), slot 12 (naked pass-through, 1 arg: returns entry EAX / partial / the current this+0x7E value / random: the selection compare), slot 18 (1 arg, buffer never
// logged by address), slot 20 (naked pass-through, 1 arg: writes the scripted `more` flag into the buffer, returns entry EAX (a stack address is replaced by a marker) / partial /
// random). Slot 115 is a naked pass-through that sometimes returns its entry EAX (only AL is tested). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSelectNotify_FrameUpdate.cpp"

namespace {
lab::MockVT T4A1D90_lvt, T4A1D90_gvt;
alignas(16) uint8_t T4A1D90_owner[0x40];
alignas(16) uint8_t T4A1D90_list[4][0x40];     // [0] = the owner's list, [1..3] = the geometries' lists
alignas(16) uint8_t T4A1D90_geom[3][0x40];
uint32_t T4A1D90_f7e = 0;

uint32_t __fastcall T4A1D90_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    if ((ref & 3) == 0) return 0u;                     // null decided by the ref: the geometry lists' vf20 results are never 0 mod 4 (the original calls vf10C on the third result unchecked)
    return (uint32_t)(uintptr_t)T4A1D90_geom[(ref >> 4) % 3];
}
uint32_t __cdecl T4A1D90_H12(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(12, ecxv, a);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return T4A1D90_f7e;
        default: return lab::ret32();
    }
}
__declspec(naked) void T4A1D90_M12() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T4A1D90_H12
        add  esp, 12
        ret  4
    }
}
void __fastcall T4A1D90_M18(void* self, void*, uint32_t* buf) {
    lab::rec(18, self);
    buf[0] = lab::ret32();
}
uint32_t __cdecl T4A1D90_H20(uint32_t eaxIn, void* ecxv, uint32_t* buf) {
    lab::rec(20, ecxv);
    const uint32_t ein = (eaxIn == (uint32_t)(uintptr_t)buf) ? 0x1A2B3C5Du : eaxIn;   // &buf is a stack address: replaced by a marker
    const uint32_t m = lab::ret32();
    buf[0] = (m & 3) == 0 ? 0u : (lab::ret32() | 1u);
    const uint32_t keep = (ecxv == (void*)T4A1D90_list[0]) ? 0u : 1u;   // results of the geometry lists are never null mod 4 (see M424330)
    switch ((m >> 4) % 3) {
        case 0: return ein | keep;
        case 1: return ((ein & 0xFFFFFF00u) | (lab::ret32() & 0xFFu)) | keep;
        default: return lab::ret32() | keep;
    }
}
__declspec(naked) void T4A1D90_M20() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T4A1D90_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl T4A1D90_H115(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(115, ecxv, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T4A1D90_M115() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T4A1D90_H115
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004A1D90, 308, ZSelectNotify_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A1D90;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T4A1D90_M424330);
    cm.sites({0x004A1DDD, 0x004A1E4C, 0x004A1E8C});
    if (!cm.ok()) c.fail("call mock setup failed");
    T4A1D90_lvt.set(5, (void*)&lab::MockU32<5>::fn);
    T4A1D90_lvt.set(12, (void*)&T4A1D90_M12);
    T4A1D90_lvt.set(18, (void*)&T4A1D90_M18);
    T4A1D90_lvt.set(20, (void*)&T4A1D90_M20);
    T4A1D90_gvt.set(115, (void*)&T4A1D90_M115);
    T4A1D90_gvt.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x90];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T4A1D90_owner, sizeof T4A1D90_owner);
    for (auto& l : T4A1D90_list) sc.add(l, sizeof l);
    for (auto& g : T4A1D90_geom) sc.add(g, sizeof g);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T4A1D90_owner, sizeof T4A1D90_owner);
        for (auto& l : T4A1D90_list) { lab::fill(c.rng, l, sizeof l); lab::putp(l, 0, T4A1D90_lvt.slot); }
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, T4A1D90_geom[k], sizeof T4A1D90_geom[k]);
            lab::putp(T4A1D90_geom[k], 0, T4A1D90_gvt.slot);
            lab::putp(T4A1D90_geom[k], 0x18, c.rng.below(4) == 0 ? nullptr : (void*)T4A1D90_list[1 + c.rng.below(3)]);
        }
        lab::putp(T4A1D90_owner, 0x18, T4A1D90_list[0]);
        lab::putp(self, 0x6E, T4A1D90_owner);
        if (c.rng.below(2) == 0) lab::put32(self, 0x7E, 0);
        std::memcpy(&T4A1D90_f7e, self + 0x7E, 4);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSelectNotify_FrameUpdate(self, nullptr); });
    }
}
