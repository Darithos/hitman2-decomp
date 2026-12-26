// Differential test: ZHM2ItemWeapon_vf111 (0x00503F50) against the original code. Lab v2: the direct call 0x00475D40 and the virtual call (slot 115) on the argument are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2ItemWeapon_vf111.cpp"

// vtable slot 115 of the argument (+0x1CC), 1 stack arg. Only AL decides the branch: AL == 0 about half of the time with random upper bits (those must reach EAX),
// otherwise a random value (including AL == 0x80 / 0xFF style values, any non-zero AL takes the copy path).
static uint32_t __fastcall ZHM2ItemWeapon_vf111_Mock115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    uint32_t r = lab::ret32();
    if (lab::ret32() & 1u) r &= ~0xFFu;                                  // AL == 0, upper bits random (sometimes all zero too)
    else if ((r & 0xFFu) == 0) r |= 0x80u;                               // AL != 0
    return r;
}

LAB_TEST(0x00503F50, 86, ZHM2ItemWeapon_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00503F50;
    lab::MockVT vt;
    vt.set(115, (void*)&ZHM2ItemWeapon_vf111_Mock115);
    lab::CallMocks cm;
    cm.mock(0x00475D40, (void*)&lab::MockU32<0x00475D40, void*>::fn);   // __thiscall callee, 1 stack arg (the argument object), result ignored
    cm.sites({0x00503F59});
    if (!cm.ok()) c.fail("call mock setup failed");
    // One block holds both objects, so that this / the argument can be the same object or overlap (the four dword copies are order dependent then).
    alignas(16) uint8_t big[0x600];
    lab::Scene sc;
    sc.add(big, sizeof big);
    static const int kPlace[][2] = {                                     // {offset of this, offset of the argument} inside `big`
        {0x000, 0x300}, {0x300, 0x000}, {0x000, 0x300}, {0x100, 0x300},  // separate objects (most cases)
        {0x200, 0x200},                                                  // the same object
        {0x000, 0x004}, {0x004, 0x000}, {0x000, 0x008}, {0x008, 0x000}, // overlapping copy windows: a source dword is overwritten by an earlier store
        {0x000, 0x001}, {0x001, 0x000}, {0x000, 0x00C}, {0x00C, 0x000}, {0x010, 0x000}, {0x000, 0x002},
    };
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, big, sizeof big);
        const unsigned pi = (i % 3 == 0) ? c.rng.below(sizeof kPlace / sizeof kPlace[0]) : c.rng.below(5);
        uint8_t* self = big + kPlace[pi][0];
        uint8_t* arg = big + kPlace[pi][1];
        lab::putp(arg, 0, vt.slot);                                      // the argument's vtable (dword 0 lies outside both copy windows)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZHM2ItemWeapon_vf111(self, nullptr, arg); });
    }
}
