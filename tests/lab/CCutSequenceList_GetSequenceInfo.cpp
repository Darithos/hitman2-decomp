// Differential test: CCutSequenceList_GetSequenceInfo (0x00491DC0, __thiscall, two arguments, RET 8) against the original code. The object at this+0x6E has a mock vtable whose slot 72
// (0x120, three stack arguments: key, id word, record pointer; RET 12) logs ECX, the arguments AND the two dwords of the record as they are on entry ({name argument, 0}: the
// pointer itself is a stack address and not logged), then writes the record in one of four ways (nothing; second dword only; both dwords; first dword only) and returns a random
// value that must NOT reach EAX. EAX of the function must be the record's second dword after the call, in full. The id comes from the word at this+0x82 (zero-extended: its
// neighbours are random, so a dword read shows up).
#include "lab.h"
#include "../../src/engine/CCutSequenceList_GetSequenceInfo.cpp"

namespace {
uint32_t __fastcall M72(void* self, void*, uint32_t key, uint32_t id, uint32_t* rec) {
    lab::rec(72, self, key, id, rec[0], rec[1]);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
        case 0: break;
        case 1: rec[1] = lab::ret32(); break;
        case 2: rec[0] = lab::ret32(); rec[1] = lab::ret32(); break;
        default: rec[0] = lab::ret32(); break;
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00491DC0, 62, CCutSequenceList_GetSequenceInfo) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00491DC0;
    lab::MockVT vt;
    vt.set(72, (void*)&M72);
    alignas(16) uint8_t self[0x100], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x6E, obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t key = c.rng.u32(), name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, name); }, [&] { return h2::impl::CCutSequenceList_GetSequenceInfo(self, nullptr, key, name); });
    }
}
