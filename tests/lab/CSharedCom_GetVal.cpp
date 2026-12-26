// Differential test: CSharedCom_GetVal (0x005B0C60, __thiscall (name, bool* pval), RET 8; EAX = the payload size or 0). The object's vtable (MockVT) has slot 44 (`call [vt+0xB0]`, 2 stack arguments (name, 0), RET 8:
// 0x005B1790 in CCom) = lab::MockPtr returning null / one of two records. The print call (`call [sys.vt+0x24]`, __cdecl, 3 stack arguments (obj, 0x00699938, name), `add esp,0xC`) goes through the system-com object
// held in the .data global 0x006A8C5C (reached via the .rdata cell 0x006643D0 = 0x006A8C5C), declared as a pointer fixture; its vtable slot 9 is a __cdecl logging mock. Records: [0] = data offset, [1] = pointer to an
// info block whose byte +0x10 bit 0 selects the print path, [2] = payload size n (0..4: the original copies the payload over its own stack argument slot), data at rec + [0] + 0xC.
#include "lab.h"
#include "../../src/engine/CSharedCom_GetVal.cpp"

namespace {
uint32_t __cdecl P24_GetVal(void* obj, const void* fmt, const char* name) {
    lab::rec(0x24, obj, fmt, name);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B0C60, 130, CSharedCom_GetVal) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint8_t*);
    const Fn original = (Fn)0x005B0C60;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t sys[0x40];
    alignas(16) uint8_t recs[2][0x60];
    alignas(16) uint8_t info[2][0x20];
    alignas(16) uint8_t bv[8];
    alignas(16) char name[8] = "abc";
    lab::MockVT vtSelf, vtSys;
    vtSelf.set(44, (void*)&lab::MockPtr<44, const void*, uint32_t>::fn);
    vtSys.set(9, (void*)&P24_GetVal);
    lab::g_retPtrs = {nullptr, recs[0], recs[1], nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs[0], sizeof recs[0]);
    sc.add(recs[1], sizeof recs[1]);
    sc.add(info[0], sizeof info[0]);
    sc.add(info[1], sizeof info[1]);
    sc.add(bv, sizeof bv);
    sc.add(name, sizeof name);
    sc.globalPtr(0x006A8C5C, sys, sizeof sys);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sys, sizeof sys);
        lab::fill(c.rng, bv, sizeof bv);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(sys, 0, vtSys.slot);
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, recs[k], sizeof recs[k]);
            lab::fill(c.rng, info[k], sizeof info[k]);
            lab::put32(recs[k], 0, c.rng.below(9));
            lab::putp(recs[k], 4, info[k]);
            lab::put32(recs[k], 8, c.rng.below(5));
            if (c.rng.below(3) == 0) memset(recs[k] + 0x0C + lab::get32(recs[k], 0), 0, 4);       // zero payload -> false
        }
        if (c.rng.below(3) == 0) bv[0] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, bv); }, [&] { return h2::impl::CSharedCom_GetVal(self, nullptr, name, bv); });
    }
}
