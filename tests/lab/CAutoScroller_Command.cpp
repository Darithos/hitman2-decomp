// Differential test: CAutoScroller::Command (0x004C2610), __thiscall RET 8 (cmd word, unused a2). w = (uint16_t)cmd: w == word[this+0x72] -> child = [this+0x6E]: child.vf212(0, 1), obj =
// child.vf170(), r = child.vf9(), obj.vf184(r) (through the vtable read BEFORE the slot-9 call), child.vf48(0), this.vf22(0x10); else w == word[this+0x74] -> this.vf23(0x10, 0). EAX = 0 (full).
// All slots are mocked with the arities the original pushes (212: 2 args, 170: 0, 9: 0, 184: 1, 48: 1, 22: 1, 23: 2); slot 170 returns the object `obj` (its own vtable has slot 184).
// The three paths (cmd == word+0x72, == word+0x74, neither; both words equal in some cases: the first wins) are driven; the high word of the cmd dword is random junk.
#include "lab.h"
#include "../../src/game/CAutoScroller_Command.cpp"

LAB_TEST(0x004C2610, 116, CAutoScroller_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C2610;
    lab::MockVT svt, cvt, ovt;
    svt.set(22, (void*)&lab::MockVoid<1022, uint32_t>::fn);
    svt.set(23, (void*)&lab::MockVoid<1023, uint32_t, uint32_t>::fn);
    cvt.set(212, (void*)&lab::MockVoid<212, uint32_t, uint32_t>::fn);
    cvt.set(9, (void*)&lab::MockU32<9>::fn);
    cvt.set(48, (void*)&lab::MockVoid<48, uint32_t>::fn);
    ovt.set(184, (void*)&lab::MockVoid<184, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t child[0x40];
    alignas(16) uint8_t obj[0x40];
    cvt.set(170, (void*)&lab::MockPtr<170>::fn);
    lab::g_retPtrs = {obj};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, svt.slot);
        lab::putp(self, 0x6E, child);
        lab::putp(child, 0, cvt.slot);
        lab::putp(obj, 0, ovt.slot);
        const uint16_t w72 = (uint16_t)c.rng.u32();
        const uint16_t w74 = (c.rng.below(5) == 0) ? w72 : (uint16_t)c.rng.u32();
        memcpy(self + 0x72, &w72, 2);
        memcpy(self + 0x74, &w74, 2);
        uint16_t w;
        switch (c.rng.below(4)) {
            case 0: w = w72; break;
            case 1: w = w74; break;
            case 2: w = (uint16_t)(w72 + 1 + c.rng.below(100)); break;
            default: w = (uint16_t)c.rng.u32(); break;
        }
        const uint32_t cmd = (c.rng.u32() & 0xFFFF0000u) | w;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, a2); }, [&] { return h2::impl::CAutoScroller_Command(self, nullptr, cmd, a2); });
    }
}
