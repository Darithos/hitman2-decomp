// Differential test: ZWINDOWS_vf205 (0x004BE240) against the original code. Lab v2 + global fixture.
//  * global 0x006A8C64 (lab::SysIf): its +0x98 object is the ECX of the direct call 0x00424310 (GeomPtrToRef), which is mocked and returns a SMALL value (1..3) so that the list entries match it often;
//  * the list is the embedded object at self+0x98 (its own vtable pointer): slot 18 (begin) fills the 12-byte iterator frame with scripted dwords, slot 21 (next) logs the CONTENTS of the frame (the stack
//    address itself differs between the two runs, the contents prove that the very same frame is handed to every call) and returns an entry block or 0, slot 17 (erase) logs the frame;
//  * entries are four mock blocks: +4 (compared with the ref), +0xC (compared with the key), +0x10 (flag byte), +8 (mask word that the function ANDs and stores back; the post-state shows it).
// The `this+0x98 == 0` exit (this == 0xFFFFFF68) cannot be driven (no object lives there); it is covered by instruction, not by value.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf205.cpp"

namespace {
uint32_t __fastcall M424310(void* self, void*, uint32_t a) {
    lab::rec(0x00424310, self, a);
    return 1u + lab::ret32() % 3u;
}
void LogIt(unsigned tag, void* self, uint32_t* it) {
    lab::rec(tag, self, it[0], it[1], it[2]);
}
uint32_t __fastcall L18(void* self, void*, uint32_t* it) {                               // begin: scripted frame contents (all 12 bytes written)
    lab::rec(18, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    return lab::ret32();
}
void* __fastcall L21(void* self, void*, uint32_t* it) {                                  // next: entry or 0 (never 0 on the first call half of the time)
    LogIt(21, self, it);
    it[0] = it[0] * 3u + 1u;
    const uint32_t r = lab::ret32();
    if (r % 5u == 0u) return nullptr;
    return lab::retPtr();
}
uint32_t __fastcall L17(void* self, void*, uint32_t* it) {                               // erase
    LogIt(17, self, it);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BE240, 149, ZWINDOWS_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BE240;
    lab::MockVT listVt;
    listVt.set(18, (void*)&L18);
    listVt.set(21, (void*)&L21);
    listVt.set(17, (void*)&L17);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x004BE258});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t ent[4][0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& e : ent) sc.add(e, sizeof e);
    sys.declare(sc);
    lab::g_retPtrs = {ent[0], ent[1], ent[2], ent[3]};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0x98, listVt.slot);
        const uint32_t mask = c.rng.below(5) == 0 ? 0xFFFFFFFFu : (c.rng.below(6) == 0 ? 0u : c.rng.u32());
        const uint32_t key = 1u + c.rng.below(3);
        for (auto& e : ent) {
            lab::fill(c.rng, e, sizeof e);
            lab::put32(e, 4, c.rng.below(5) == 0 ? c.rng.u32() : 1u + c.rng.below(3));
            lab::put32(e, 0xC, c.rng.below(5) == 0 ? c.rng.u32() : 1u + c.rng.below(3));
            if (c.rng.coin()) e[0x10] = 0;
            switch (c.rng.below(4)) {
                case 0: lab::put32(e, 8, mask & c.rng.u32()); break;                       // all bits inside the mask: becomes 0 -> erase
                case 1: lab::put32(e, 8, 0); break;
                default: break;
            }
        }
        const uint32_t geom = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mask, key, geom); },
                  [&] { return h2::impl::ZWINDOWS_vf205(self, nullptr, mask, key, geom); });
    }
    lab::g_retPtrs.clear();
}
