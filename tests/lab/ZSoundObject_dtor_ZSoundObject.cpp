// Differential test: ZSoundObject::~ZSoundObject body (0x00454440) against the original code. __thiscall without stack arguments (plain RET); EAX = the manager pointer (early exit), 0, or the result of the last
// manager vf67 call (+0x10C, entered with EAX = [this+0x30]; naked pass-through mock) -- compared in full.
// Global fixture g_pSysInterface (lab::SysIf): [+0x189C] = the manager object (null in a sixth of the cases; byte [+0xC] zero / non-zero), [+0x98] = the engine block. Mocks: 0x00424330 (thiscall, 1 arg, RET 4, mocked at
// 0x00454473: a record block or 0; the record's slot 127 (+0x1FC, 1 arg) is mocked), 0x004242E0 (stdcall 1 arg, RET 4, mocked at 0x004544A7; ECX is ignored by the real function), manager slots 68 (+0x110, 2 args, writes
// the whole 8-byte stack buffer it is given) and 67 (+0x10C, 1 arg, naked pass-through). The 8-byte buffer is logged by value (its address is a stack address).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSoundObject_dtor_ZSoundObject.cpp"

namespace {
alignas(16) uint8_t Tsd_rec[0x40], Tsd_mgr[0x20];
uint32_t Tsd_pass(uint32_t e) {
    switch (lab::ret32() % 3) {
        case 0: return e;
        case 1: return (e & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __fastcall Tsd_M424330(void* self, void*, uint32_t key) {
    lab::rec(0x00424330u, self, key);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsd_rec));
}
uint32_t __stdcall Tsd_M4242e0(uint32_t a) { lab::rec(0x004242E0u, nullptr, a); return lab::ret32(); }
void __fastcall Tsd_M127(void* self, void*, uint32_t a) { lab::rec(127u, self, a); }
void __fastcall Tsd_M68(void* self, void*, uint32_t a, uint32_t buf) {
    const uint32_t b0 = lab::get32(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 0), b1 = lab::get32(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 4);
    lab::rec(68u, self, a, b0, b1);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 0, lab::ret32());
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 4, lab::ret32());
}
uint32_t __cdecl Tsd_H67(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(67u, ecxIn, a); lab::g_env.log.push_back(eaxIn); return Tsd_pass(eaxIn); }
__declspec(naked) void Tsd_M67() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call Tsd_H67
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x00454440, 240, ZSoundObject_dtor_ZSoundObject) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00454440;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Tsd_M424330);
    cm.mock(0x004242E0, (void*)&Tsd_M4242e0);
    cm.sites({0x00454473, 0x004544A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x80];
    static lab::MockVT mvt, rvt;
    mvt.set(68, (void*)&Tsd_M68);
    mvt.set(67, (void*)&Tsd_M67);
    rvt.set(127, (void*)&Tsd_M127);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(Tsd_rec, sizeof Tsd_rec);
    sc.add(Tsd_mgr, sizeof Tsd_mgr);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Tsd_rec, sizeof Tsd_rec);
        lab::fill(c.rng, Tsd_mgr, sizeof Tsd_mgr);
        sys.fill(c.rng);
        lab::putp(Tsd_rec, 0, rvt.slot);
        lab::putp(Tsd_mgr, 0, mvt.slot);
        Tsd_mgr[0xC] = c.rng.below(3) == 0 ? static_cast<uint8_t>(c.rng.u32() | 1u) : 0;
        lab::putp(sys.blk, 0x189C, c.rng.below(6) == 0 ? nullptr : (void*)Tsd_mgr);
        for (uint32_t off : {0u, 0x34u, 0x70u, 0x2Cu, 0x30u}) if (c.rng.below(3) == 0) lab::put32(self, off, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSoundObject_dtor_ZSoundObject(self, nullptr); });
    }
}
