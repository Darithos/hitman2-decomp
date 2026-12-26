// Differential test: ZActor_vf005 (0x00463D10, ZActor::Save, 1,031 bytes) against the original code. First function over 1,000 bytes: written as TWO path-group blocks
// of the one address (docs/FNLAB.md, last section); tools/lab_run.py merges their verdicts, cases and coverage.
//   _p1  this->0x5AD == 0: the straight line (62 direct calls); the optional block 0x00463E4C..0x00463E9F is not reached.
//   _p2  this->0x5AD -> a 0x20-byte table header: the optional block (three stream->vf4 raw writes and one more i32).
// Mocked direct callees (all __thiscall, RET 4, read in their asm): 0x00480790 (base Save), 0x0042BDC0 / 0x0042BE00 / 0x0042BE80 (stream operators; SCRIPTED RANDOM results
// although the real ones return their receiver: random results prove that each chain hands the previous result on as the next receiver), 0x00424310 (GeomPtrToRef, receiver =
// the engine object of g_pSysInterface) and 0x005E5F20, whose mock does what the real one does (copy the dword behind its argument into the stack temporary at ECX) and logs
// only the argument (the temporary's address differs between the two runs). Virtual: slot 4 of the stream's own vtable (pointer, byte count; RET 8).
// The stream is a real block (the original calls through its vtable in _p2); its low address byte is what the b8 call of `has` carries in bits 8..31.
// Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf, declared in BOTH blocks. EAX = (result of the last 0x0042BE00 & 0xFFFFFF00) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf005.cpp"

namespace {
uint32_t __fastcall ZA5_Mock5E5F20(void* self, void*, uint32_t p) {
    lab::rec(0x005E5F20, nullptr, p);
    *(uint32_t*)self = *(const uint32_t*)(uintptr_t)p;
    return (uint32_t)(uintptr_t)self;
}

void ZA5_Run(lab::Ctx& c, bool withTable, int iterations) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00463D10;
    lab::CallMocks cm;
    cm.mock(0x00480790, (void*)&lab::MockU32<0x00480790, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005E5F20, (void*)&ZA5_Mock5E5F20);
    cm.sites({0x00463D1B, 0x00463D37, 0x00463D3E, 0x00463D45, 0x00463D5F, 0x00463D76, 0x00463D7D, 0x00463D84, 0x00463D8B, 0x00463DA7, 0x00463DAE, 0x00463DB5, 0x00463DC3,
              0x00463DD1, 0x00463DDF, 0x00463DED, 0x00463E02, 0x00463E09, 0x00463E20, 0x00463E28, 0x00463E43, 0x00463E6B, 0x00463EC7, 0x00463ECE, 0x00463ED5, 0x00463EDC,
              0x00463EE3, 0x00463EF1, 0x00463EFF, 0x00463F0D, 0x00463F2D, 0x00463F34, 0x00463F3B, 0x00463F54, 0x00463F5B, 0x00463F77, 0x00463F7E, 0x00463F85, 0x00463FA8,
              0x00463FAF, 0x00463FB6, 0x00463FBD, 0x00463FDB, 0x00463FE2, 0x00463FE9, 0x00463FF7, 0x00464005, 0x00464013, 0x00464021, 0x00464042, 0x00464049, 0x00464050,
              0x00464057, 0x0046406B, 0x00464079, 0x00464087, 0x00464095, 0x004640A3, 0x004640B1, 0x004640BF, 0x004640CD, 0x004640DB, 0x004640EB, 0x004640F9, 0x00464109});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t table[0x20];
    lab::MockVT svt;
    svt.set(4, (void*)&lab::MockU32<4, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(table, sizeof table);
    sys.declare(sc);
    for (int i = 0; i < iterations; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, table, sizeof table);
        sys.fill(c.rng);
        lab::putp(stream, 0, svt.slot);
        if (withTable) lab::putp(self, 0x5AD, table);
        else lab::put32(self, 0x5AD, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZActor_vf005(self, nullptr, (uint32_t)(uintptr_t)stream); });
    }
}
} // namespace

LAB_TEST(0x00463D10, 1031, ZActor_vf005_p1) { ZA5_Run(c, false, 3000); }
LAB_TEST(0x00463D10, 1031, ZActor_vf005_p2) { ZA5_Run(c, true, 3000); }
