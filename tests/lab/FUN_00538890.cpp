// Differential test: FUN_00538890 (0x00538890, __thiscall, no stack argument, plain RET) against the original. this holds 0..8 entries of 0x54 bytes at +0x170 (count +0x16C;
// names drawn from a pool of four short strings so that names often match); mocked: 0x00424330 (RET 4, a scripted g), 0x0040D7D0 (ECX = handle, plain RET: null or one of two
// objects whose name pointer +0xA4 points at a pool string; slot 33 one argument, AL zero half of the time), [this+0xC20] slot 60 (one argument: a FRAME record, logged by
// contents: handle + a hash of the name bytes up to the NUL), 0x00539010 (__thiscall RET 4: logs a hash of the 0x54 bytes behind its pointer). EAX compared in full; the list in
// this is compared through the post-state.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00538890.cpp"

namespace {
uint8_t* T538890_obj[3] = {nullptr, nullptr, nullptr};
uint32_t T538890_hash(const uint8_t* p, uint32_t n) { uint32_t h = 2166136261u; for (uint32_t k = 0; k < n; ++k) h = (h ^ p[k]) * 16777619u; return h; }
void* __fastcall T538890_MD7D0(void* ecx, void*) {
    lab::rec(0x0040D7D0, ecx);
    const uint32_t r = lab::ret32() & 3;
    return r == 3 ? nullptr : T538890_obj[r % 2];
}
uint32_t __fastcall T538890_S60(void* self, void*, const uint8_t* rec) {
    uint32_t n = 0;
    while (n < 0x44 && rec[4 + n] != 0) ++n;
    lab::rec(60, self, h2::rd<uint32_t>(rec, 0), T538890_hash(rec + 4, n), n);
    return lab::ret32();
}
uint32_t __fastcall T538890_M9010(void* ecx, void*, const uint8_t* e) {
    lab::rec(0x00539010, ecx, T538890_hash(e, 0x54), h2::rd<uint32_t>(e, 0x10));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00538890, 568, FUN_00538890) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00538890;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x0040D7D0, (void*)&T538890_MD7D0);
    cm.mock(0x00539010, (void*)&T538890_M9010);
    cm.sites({0x005388AB, 0x00538913, 0x00538AB3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj, vtL;
    vtObj.set(33, (void*)&lab::MockBool<33, uint32_t>::fn);
    vtL.set(60, (void*)&T538890_S60);
    static const char* const pool[4] = {"", "a", "ab", "abc"};
    alignas(16) uint8_t self[0xC40];
    alignas(16) uint8_t obj0[0xB0], obj1[0xB0], objL[0x20], strs[0x40];
    T538890_obj[0] = obj0;
    T538890_obj[1] = obj1;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj0, sizeof obj0);
    sc.add(obj1, sizeof obj1);
    sc.add(objL, sizeof objL);
    sc.add(strs, sizeof strs);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj0, sizeof obj0);
        lab::fill(c.rng, obj1, sizeof obj1);
        lab::fill(c.rng, objL, sizeof objL);
        sys.fill(c.rng);
        std::memset(strs, 0, sizeof strs);
        for (int k = 0; k < 4; ++k) std::memcpy(strs + 0x10 * k, pool[k], std::strlen(pool[k]));
        const uint32_t cnt = c.rng.below(9);
        lab::put32(self, 0x16C, cnt);
        for (uint32_t k = 0; k < cnt; ++k) {
            uint8_t* e = self + 0x170 + k * 0x54;
            const char* s = pool[c.rng.below(4)];
            std::memcpy(e + 0x14, s, std::strlen(s) + 1);
        }
        lab::putp(obj0, 0, vtObj.slot);
        lab::putp(obj1, 0, vtObj.slot);
        lab::putp(obj0, 0xA4, strs + 0x10 * c.rng.below(4));
        lab::putp(obj1, 0xA4, strs + 0x10 * c.rng.below(4));
        lab::putp(self, 0xC20, objL);
        lab::putp(objL, 0, vtL.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00538890(self, nullptr); });
    }
}
