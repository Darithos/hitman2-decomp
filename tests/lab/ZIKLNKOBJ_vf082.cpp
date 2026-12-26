// Differential test: ZIKLNKOBJ_vf082 (0x00471700) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h).
// Direct calls mocked (callmock.h): 0x005BBFA0 (cur, 0, 0x2001D; RET 8) and 0x0047C7D0 (this; plain RET), both logged.
// Virtual calls are mocked per object (MockVT):
//   this (self):    slot 9 (0x24) -> the list object `ob`; slot 205 (0x334) logged; slot 226 (0x388, NO stack argument, plain RET) -> random full EAX (the original pushes a pointer BEFORE this call
//                   and 0x374 consumes it, so the argument count matters); slot 221 (0x374, RET 8): (r388, ptr) logs r388 and WRITES 12 bytes of scripted floats at ptr (the original's frame
//                   +4 .. +16; a stack address, logged as a marker) -> random full EAX, which the function returns.
//   ob:             +8 = the first list cursor (zero in a quarter of the cases: the loop is skipped); slot 21 (0x54) writes the WHOLE 16-byte frame at ptr: the next cursor (non-zero for the first
//                   few calls, then 0) and garbage in the other three dwords.
//   [sys+0x189C]:   null in a quarter of the cases (skips the two string lookups); else an object whose slot 23 (0x5C) logs the string pointer and returns a random value; the FIRST lookup
//                   sometimes re-points [sys+0x189C] at a second object (proves the re-read of the global and of the field).
//   [[sys+0x98]+0xAD8]: object with slot 144 (0x240, (name, 0)) returning the `po` object whose slot 128 (0x200) receives `this`.
// The float result: this+0x1ED := frame.y + [0x6489E8] (x87, unaligned store): the post-state of `self` compares the bits (NaN/denormal patterns included).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKLNKOBJ_vf082.cpp"

namespace {
uint8_t* g_ob = nullptr;
uint8_t* g_po = nullptr;
uint8_t* g_obj1b = nullptr;
uint8_t* g_blk = nullptr;
int g_iter = 0, g_limit = 0, g_n23 = 0;
bool g_flip = false;

uint32_t __fastcall M9(void* self, void*) { lab::rec(9, self); return (uint32_t)(uintptr_t)g_ob; }
uint32_t __fastcall M21(void* self, void*, uint8_t* p) {
    lab::rec(21, self);
    uint32_t w[4];
    w[0] = (g_iter++ < g_limit) ? (lab::ret32() | 1u) : 0u;
    for (int i = 1; i < 4; ++i) w[i] = lab::ret32();
    memcpy(p, w, 16);                                    // the whole 16-byte frame of the original
    return lab::ret32();
}
uint32_t __fastcall M226(void* self, void*) { lab::rec(226, self); return lab::ret32(); }
uint32_t __fastcall M221(void* self, void*, uint32_t r388, uint8_t* p) {
    lab::rec(221, self, r388);
    uint32_t w[3];
    for (int i = 0; i < 3; ++i) w[i] = lab::specialF32(lab::g_env.ret);
    memcpy(p, w, 12);
    return lab::ret32();
}
uint32_t __fastcall M23(void* self, void*, uint32_t str) {
    lab::rec(23, self, str);
    if (g_n23++ == 0 && g_flip) lab::putp(g_blk, 0x189C, g_obj1b);
    return lab::ret32();
}
uint32_t __fastcall M144(void* self, void*, uint32_t name, uint32_t z) { lab::rec(144, self, name, z); return (uint32_t)(uintptr_t)g_po; }
void reset() { g_iter = 0; g_n23 = 0; }
} // namespace

LAB_TEST(0x00471700, 243, ZIKLNKOBJ_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00471700;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, U, U>::fn);
    cm.mock(0x0047C7D0, (void*)&lab::MockU32<0x0047C7D0>::fn);
    cm.sites({0x00471720, 0x00471742});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t ob[0x40], po[0x40], obj1[0x40], obj1b[0x40], fobj[0x40];
    lab::MockVT svt, obvt, povt, v1, fvt;
    svt.set(9, (void*)&M9);
    svt.set(205, (void*)&lab::MockU32<205>::fn);
    svt.set(226, (void*)&M226);
    svt.set(221, (void*)&M221);
    obvt.set(21, (void*)&M21);
    povt.set(128, (void*)&lab::MockU32<128, void*>::fn);
    v1.set(23, (void*)&M23);
    fvt.set(144, (void*)&M144);
    g_ob = ob; g_po = po; g_obj1b = obj1b;
    lab::SysIf sys;
    g_blk = sys.blk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ob, sizeof ob);
        lab::fill(c.rng, po, sizeof po);
        lab::fill(c.rng, obj1, sizeof obj1);
        lab::fill(c.rng, obj1b, sizeof obj1b);
        lab::fill(c.rng, fobj, sizeof fobj);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(ob, 0, obvt.slot);
        lab::putp(po, 0, povt.slot);
        lab::putp(obj1, 0, v1.slot);
        lab::putp(obj1b, 0, v1.slot);
        lab::putp(fobj, 0, fvt.slot);
        if (c.rng.below(4) == 0) lab::put32(ob, 8, 0);                                 // empty list
        else lab::put32(ob, 8, c.rng.u32() | 1u);
        g_limit = (int)c.rng.below(5);
        g_flip = c.rng.below(2) == 0;
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x189C, 0);                        // no object at sys+0x189C
        else lab::putp(sys.blk, 0x189C, obj1);
        lab::putp(sys.engine, 0xAD8, fobj);
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(self); }, [&] { reset(); return h2::impl::ZIKLNKOBJ_vf082(self, nullptr); });
    }
}
