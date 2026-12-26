// Differential test: ZTRACKLNKHM2_vf110 (0x00509880): EH-framed loader with a string scan + copy, two peek-guarded stream reads, two geometry look-ups through g_pSysInterface, local string
// objects (S1 / S2: 0x80 bytes of room each, filled completely by the vf113 mock and hashed by the destructor mock) and a final call of the partial-EAX callee 0x005BF900.
//   * mocked (call sites): 0x00463C00 (0x005098A6, RET 4), 0x004DFA10 (0x005098D1, __cdecl: returns the copy buffer; it also swaps this[0x58] to the other name half of the time:
//     the copy source is re-read after the call), 0x005BF8E0 (0x005098F3 / 0x00509912: AL == 8 half of the time), 0x005C0240 (0x00509906 / 0x00509925: writes a scripted dword), 0x00424330
//     (0x00509939 / 0x0050999E: geometry block A, B or NULL), 0x005B3060 (0x00509975 / 0x005099DA: ECX = the vf113 result), 0x005B28D0 (0x00509989 / 0x005099EE / 0x00509A1C: the string
//     destructor: logs a hash of the 0x80 bytes it is given, returns a full random EAX), 0x005BF900 (0x00509A28: NAKED pass-through of its entry EAX half of the time);
//     virtual: this slot 113 (2 stack args: the string buffer and 1), geometry slot 115 (AL scripted, junk above);
//   * names are 1..0x3E characters, the copy buffer is 0x100 bytes; the allocator never returns NULL (the original would fault in the copy loop: not driven).
// The handles this[0x746] / this[0x74A] come from the stream mock (random) or stay 0 (peek != 8). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf110.cpp"

namespace {
alignas(16) uint8_t g_self[0x800], g_stream[0x40], g_geomA[0x40], g_geomB[0x40], g_nameA[0x80], g_nameB[0x80], g_buf[0x100];
lab::MockVT g_vtSelf, g_vtGeom;
bool g_swapName = false;

uint32_t hashBytes(const uint8_t* p, unsigned n) { uint32_t h = 2166136261u; for (unsigned i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u; return h; }
uint32_t classify(const void* p) {
    const uintptr_t a = (uintptr_t)p, b = (uintptr_t)g_self;
    return (a >= b && a < b + sizeof g_self) ? (uint32_t)(a - b) : 0xFFFFFFFFu;
}
uint32_t __cdecl AllocMock(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    if (g_swapName) lab::putp(g_self, 0x58, lab::get32(g_self, 0x58) == (uint32_t)(uintptr_t)g_nameA ? (void*)g_nameB : (void*)g_nameA);
    return (uint32_t)(uintptr_t)g_buf;
}
uint32_t __fastcall Peek(void* self, void*) {
    lab::rec(0x005BF8E0u, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 0x100) ? 8u : (lab::ret32() & 0xFF));
}
uint32_t __fastcall StreamRead(void* self, void*, uint32_t* ptr, uint32_t count) {
    lab::rec(0x005C0240u, self, classify(ptr), count);
    *ptr = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall GeomRef(void* self, void*, uint32_t h) {
    lab::rec(0x00424330u, self, h);
    switch (lab::ret32() % 4) { case 0: return 0u; case 1: return (uint32_t)(uintptr_t)g_geomA; default: return (uint32_t)(uintptr_t)g_geomB; }
}
uint32_t __fastcall Vf113(void* self, void*, uint8_t* buf, uint32_t one) {
    lab::rec(113u, self, one);
    memset(buf, (int)(lab::ret32() & 0xFF), 0x80);                 // the whole room of the string object
    lab::put32(buf, 0, lab::ret32()); lab::put32(buf, 0x7C, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall StrDtor(void* self, void*) {
    lab::rec(0x005B28D0u, nullptr, hashBytes((const uint8_t*)self, 0x80));
    return lab::ret32();
}
uint32_t __cdecl SkipImpl(uint32_t eaxIn, uint32_t self) {
    lab::rec(0x005BF900u, (const void*)(uintptr_t)self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void SkipMock() { __asm { push ecx
                                            push eax
                                            call SkipImpl
                                            add  esp, 8
                                            ret } }
void makeName(lab::Rng& r, uint8_t* n) {
    const unsigned len = (r.below(4) == 0) ? r.below(2) : r.below(0x3E);
    for (unsigned i = 0; i < len; ++i) n[i] = (uint8_t)(1 + r.below(255));
    n[len] = 0;
}
} // namespace

LAB_TEST(0x00509880, 456, ZTRACKLNKHM2_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00509880;
    lab::CallMocks cm;
    cm.mock(0x00463C00, (void*)&lab::MockU32<0x00463C00, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.mock(0x005BF8E0, (void*)&Peek);
    cm.mock(0x005C0240, (void*)&StreamRead);
    cm.mock(0x00424330, (void*)&GeomRef);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005B28D0, (void*)&StrDtor);
    cm.mock(0x005BF900, (void*)&SkipMock);
    cm.sites({0x005098A6, 0x005098D1, 0x005098F3, 0x00509906, 0x00509912, 0x00509925, 0x00509939, 0x00509975, 0x00509989, 0x0050999E, 0x005099DA, 0x005099EE, 0x00509A1C, 0x00509A28});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtSelf.set(113, (void*)&Vf113);
    g_vtGeom.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self); sc.add(g_stream, sizeof g_stream); sc.add(g_geomA, sizeof g_geomA); sc.add(g_geomB, sizeof g_geomB);
    sc.add(g_nameA, sizeof g_nameA); sc.add(g_nameB, sizeof g_nameB); sc.add(g_buf, sizeof g_buf);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self); lab::fill(c.rng, g_stream, sizeof g_stream); lab::fill(c.rng, g_geomA, sizeof g_geomA); lab::fill(c.rng, g_geomB, sizeof g_geomB);
        lab::fill(c.rng, g_buf, sizeof g_buf);
        makeName(c.rng, g_nameA); makeName(c.rng, g_nameB);
        sys.fill(c.rng);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_geomA, 0, g_vtGeom.slot);
        lab::putp(g_geomB, 0, g_vtGeom.slot);
        lab::putp(g_self, 0x58, c.rng.coin() ? g_nameA : g_nameB);
        g_swapName = c.rng.coin();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_stream); }, [&] { return h2::impl::ZTRACKLNKHM2_vf110(g_self, nullptr, g_stream); });
    }
}
