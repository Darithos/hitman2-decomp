// Differential test: ZSysFile_PrintBigFiles (0x0040EA30, __thiscall, no stack args, plain RET, entryEax on the null-list path). The object at this+4 has a mock vtable: slot 18 (fills the 12-byte
// buffer it is given with scripted bytes), slot 21 (logs the buffer CONTENTS, returns an entry block or null), and every entry block holds a pointer to an object whose slot 5 logs the string
// argument. this+4 is null in a quarter of the cases (EAX = the caller's entry EAX then, 0 otherwise). The original is entered through lab::EaxThunk; full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZSysFile_PrintBigFiles.cpp"

namespace {
uint32_t __fastcall M18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, void* buf) {
    lab::rec(21, self, lab::get32(buf, 0), lab::get32(buf, 4), lab::get32(buf, 8));
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x0040EA30, 76, ZSysFile_PrintBigFiles) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040EA30);
    const Fn original = th.as<Fn>();
    lab::MockVT lvt, yvt;
    lvt.set(18, (void*)&M18);
    lvt.set(21, (void*)&M21);
    yvt.set(5, (void*)&lab::MockVoid<5, uint32_t>::fn);
    alignas(16) uint8_t self[0x20], list[0x20], ent[3][16], yo[3][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int k = 0; k < 3; ++k) { sc.add(ent[k], sizeof ent[k]); sc.add(yo[k], sizeof yo[k]); }
    lab::g_retPtrs = {ent[0], ent[1], ent[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, ent[k], sizeof ent[k]);
            lab::fill(c.rng, yo[k], sizeof yo[k]);
            lab::putp(yo[k], 0, yvt.slot);
            lab::putp(ent[k], 0, yo[k]);
        }
        lab::putp(list, 0, lvt.slot);
        lab::putp(self, 4, c.rng.below(4) == 0 ? nullptr : (void*)list);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSysFile_PrintBigFiles(self, k); });
    }
    lab::g_retPtrs.clear();
}
