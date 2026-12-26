// Differential test: ZItemContainer_vf179 (0x00479050) against the original code. Lab v2 + g_pSysInterface (SysIf fixture).
//  * a1 = 0 (open) or random (close); this->0x8C = 0 or random; this->0x88 = 0 or a list object; this->vf177()->vf193() = 0 or a list object.
//  * list objects (vf18 begin, vf20 next): the iterator is passed as the address of a 12-byte frame local, so the mocks compare it by VALUE: vf18 writes 12 scripted bytes,
//    vf20 logs the 12 bytes, writes 12 new ones (first dword 0 a third of the time: the loop ends) and returns a scripted item handle.
//  * 0x00424330 (engine, handle -> object; RET 4): mocked, returns one of two item objects (never null: the original dereferences it unchecked); items have [+4] = 0 or a name
//    pointer value and vf181 (1 arg) mocked.
//  * 0x00473F60 (this, n; RET 4): mocked, returns 0 a third of the time, else one of two widget objects with vf43 (8 args) mocked: its text-buffer arguments are frame addresses in
//    the open path, compared by value (the 0x30 bytes and arg1 == arg2), the 0x006A537C addresses of the close path are logged as values. 0x0048A960 / 0x0048A970 run for real (they
//    flip bit 0 of widget+0x84, compared in the post-state).
//  * the string table (engine+0xAE0, vf0 with 2 args) and sys->vf64() -> F with F->vtbl[66] (__cdecl F, buf, s1, s2: writes the 0x30-byte buffer, memset + 4 dwords) are mocked.
//  * 0x00473D00 (this, a1, a2, a3; RET 0xC) mocked: its random full EAX is the returned value.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_vf179.cpp"

namespace {
uint8_t* g_x = nullptr;
uint8_t* g_lst = nullptr;
uint8_t* g_items[2] = {};
uint8_t* g_w[2] = {};
uint8_t* g_F = nullptr;
bool g_lstNull = false;

void logBytes(const void* p, unsigned n) { for (unsigned i = 0; i < n; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]); }

void* __fastcall M177(void* self, void*) { lab::rec(177, self); return g_x; }
void* __fastcall M193(void* self, void*) { lab::rec(193, self); return g_lstNull ? nullptr : g_lst; }
uint32_t __fastcall M18(void* self, void*, void* it) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) lab::put32(it, 4 * i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* it) {
    lab::rec(20, self);
    logBytes(it, 12);
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    return lab::ret32();
}
void* __fastcall M424330(void* self, void*, uint32_t h) { lab::rec(0x00424330, self, h); return g_items[lab::ret32() & 1]; }
void* __fastcall M473F60(void* self, void*, uint32_t n) {
    lab::rec(0x00473F60, self, n);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? nullptr : g_w[r & 1];
}
uint32_t __fastcall M43(void* self, void*, uint32_t a, uint32_t b, uint32_t c3, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h) {
    if (a == 0x006A537Cu) {
        lab::rec(43, self, a, b, c3, d, e, f, g, h);
    } else {
        lab::rec(0x4300u, self, a == b ? 1u : 0u, c3, d, e, f, g, h);
        logBytes((const void*)(uintptr_t)a, 0x30);
    }
    return lab::ret32();
}
void* __fastcall M64(void* self, void*) { lab::rec(64, self); return g_F; }
uint32_t __cdecl MFmt(void* F, void* buf, uint32_t s1, uint32_t s2) {
    lab::rec(66, F, s1, s2);
    memset(buf, (int)(lab::ret32() & 0xFF), 0x30);
    for (int i = 0; i < 4; ++i) lab::put32(buf, 4 * (lab::ret32() % 12), lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00479050, 660, ZItemContainer_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00479050;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00473F60, (void*)&M473F60);
    cm.mock(0x00473D00, (void*)&lab::MockU32<0x00473D00, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004790D3, 0x004791E3, 0x0047929D, 0x004790DE, 0x0047921C, 0x00479255, 0x004792D7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtS, vtX, vtL, vtO, vtW, vtT, vtF;
    vtS.set(177, (void*)&M177);
    vtX.set(193, (void*)&M193);
    vtL.set(18, (void*)&M18);
    vtL.set(20, (void*)&M20);
    vtO.set(181, (void*)&lab::MockVoid<181, uint32_t>::fn);
    vtW.set(43, (void*)&M43);
    vtT.set(0, (void*)&lab::MockU32<0x7AB0, uint32_t, uint32_t>::fn);
    vtF.set(66, (void*)&MFmt);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t x[0x20], lst[0x20], l88[0x20], o1[0x20], o2[0x20], w1[0x100], w2[0x100], tbl[0x20], F[0x20];
    g_x = x; g_lst = lst; g_items[0] = o1; g_items[1] = o2; g_w[0] = w1; g_w[1] = w2; g_F = F;
    lab::SysIf sys;
    sys.vt.set(64, (void*)&M64);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(x, sizeof x);
    sc.add(lst, sizeof lst);
    sc.add(l88, sizeof l88);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sc.add(w1, sizeof w1);
    sc.add(w2, sizeof w2);
    sc.add(tbl, sizeof tbl);
    sc.add(F, sizeof F);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (uint8_t* b : {x, lst, l88, o1, o2, tbl, F}) lab::fill(c.rng, b, 0x20);
        lab::fill(c.rng, w1, sizeof w1);
        lab::fill(c.rng, w2, sizeof w2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(x, 0, vtX.slot);
        lab::putp(lst, 0, vtL.slot);
        lab::putp(l88, 0, vtL.slot);
        lab::putp(o1, 0, vtO.slot);
        lab::putp(o2, 0, vtO.slot);
        lab::putp(w1, 0, vtW.slot);
        lab::putp(w2, 0, vtW.slot);
        lab::putp(tbl, 0, vtT.slot);
        lab::putp(F, 0, vtF.slot);
        lab::putp(sys.engine, 0xAE0, tbl);
        if (c.rng.coin()) lab::put32(o1, 4, 0);
        if (c.rng.coin()) lab::put32(o2, 4, 0);
        const uint32_t a1 = c.rng.coin() ? 0u : c.rng.u32() | 1u;
        self[0x8C] = c.rng.below(3) == 0 ? (uint8_t)(c.rng.u32() | 1u) : (uint8_t)0;
        lab::putp(self, 0x88, c.rng.below(4) == 0 ? nullptr : l88);
        g_lstNull = c.rng.below(5) == 0;
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZItemContainer_vf179(self, nullptr, a1, a2, a3); });
    }
}
