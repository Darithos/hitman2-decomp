// Differential test: ZConditionList_vf087 (0x0046CD60) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). Direct calls mocked (callmock.h):
//  * 0x004206E0 (RegisterZMsg, thiscall on [sys+0x98], 4 stack args = 2 global ADDRESSES, 0, 0x351): logs receiver + arguments and returns a scripted EAX (g_id, random 32 bits per case;
//    arg 1 is built so that the low words are equal / differ in one bit / are unrelated, and the high words are random: a 32-bit instead of a 16-bit compare is caught);
//  * 0x0046D2A0 (fills the 0x18-byte list object on the stack): logs `this` and a HASH of the object's initialised fields (vtable, +4/+8/+0xC, byte +0x14: the stack address itself differs
//    between the original's frame and ours), then writes the WHOLE 0x18 bytes (R2: the original's frame room); *out receives the dword at +4 of that object;
//  * 0x005DE610 (the object's destructor, ECX = the stack object): logs a hash of all 0x18 bytes;
//  * 0x0043E7D0 (base handler, thiscall, 2 stack args) and the virtual slot 140 (+0x230, no args).
// The result is 0 on every path (full EAX compared). `out` (arg 2) is a valid test block on the equal-id path (it is dereferenced only there). The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf087.cpp"

namespace {
uint32_t g_id;
uint32_t fnv(const uint8_t* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u;
    return h;
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t cc, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, cc, d);
    return g_id;
}
uint32_t __fastcall M46D2A0(void* self, void*, uint8_t* obj) {
    lab::rec(0x0046D2A0, self);
    uint8_t init[0x11];
    memcpy(init, obj, 0x10);                                   // vtable, +4, +8, +0xC
    init[0x10] = obj[0x14];                                    // the byte at +0x14
    lab::g_env.log.push_back(fnv(init, 0x11));
    for (size_t k = 0; k < 0x18; k += 4) lab::put32(obj, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5DE610(void* self, void*) {
    lab::rec(0x005DE610, nullptr);
    lab::g_env.log.push_back(fnv(static_cast<const uint8_t*>(self), 0x18));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046CD60, 184, ZConditionList_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046CD60;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x0046D2A0, (void*)&M46D2A0);
    cm.mock(0x005DE610, (void*)&M5DE610);
    cm.mock(0x0043E7D0, (void*)&lab::MockU32<0x0043E7D0, uint32_t, uint32_t>::fn);
    cm.sites({0x0046CD99, 0x0046CDD4, 0x0046CDEF, 0x0046CDFE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(140, (void*)&lab::MockU32<140>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t outBlk[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outBlk, sizeof outBlk);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        g_id = c.rng.u32();
        const uint32_t sel = c.rng.below(4);
        uint32_t a1;
        if (sel <= 1) a1 = (g_id & 0xFFFFu) | (c.rng.u32() << 16);                       // equal low words
        else if (sel == 2) a1 = ((g_id ^ (1u << c.rng.below(16))) & 0xFFFFu) | (g_id & 0xFFFF0000u);   // one bit apart, same high word
        else { a1 = c.rng.u32(); if (((a1 ^ g_id) & 0xFFFFu) == 0) a1 ^= 1u; }          // unrelated, but never equal (out may be junk here)
        const uint32_t out = (sel == 3 && (c.rng.u32() & 1)) ? c.rng.u32() : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(outBlk));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, out); }, [&] { return h2::impl::ZConditionList_vf087(self, nullptr, a1, out); });
    }
}
