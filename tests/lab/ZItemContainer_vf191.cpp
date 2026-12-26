// Differential test: ZItemContainer_vf191 (0x004793E0) against the original code. Everything the function calls is mocked.
//  * 0x00424330 (GeomRefToPtr, site 0x00479413): returns one of two geometry blocks G (never null: used unchecked); 0x00424310 (GeomPtrToRef, site 0x004794B9): logs ECX / the argument and sometimes
//    SWITCHES G's vtable (vtGeomA -> vtGeomB), which differ only in slot 179: the original calls slot 179 through the vtable pointer it saved BEFORE that call (`mov ebp,[esi]`), every other slot of G through a
//    fresh read, so a reimplementation that re-reads the vtable for slot 179 (or caches the others) shows in the log;
//  * this slot 177 (no args; first call = X, second call = Y, each one of four entity blocks), this slot 113 and G's slot 113 (2 stack args (out, 1): they WRITE ALL 0x80 BYTES of the string object (R2) and
//    log no stack addresses), G's slots 179 (3 args) / 181 (1 arg) / 172 (2 args: logged BY VALUE: 36 matrix bytes and 12 vector bytes, so the right buffers with the right contents must arrive);
//  * the entity blocks' vtable: slot 192 (X.vf192(G), 1 arg, RET 4) and slot 144 (Y.vf144(&"..", 0), 2 args, RET 8) are NAKED pass-throughs: half of the time they return their ENTRY EAX unchanged
//    (= X resp. Y, with the low byte of X chosen both zero and non-zero: only AL is tested), else a scripted value (AL = 0/1 with junk above; vf144: 0 or a pointer to an entity block). The original's EAX = X / Y at
//    the call: only a reimplementation that preloads it matches;
//  * 0x005B3060 (c_str, 1 arg = the vf113 result), 0x005B28D0 (string dtor: writes all 0x80 bytes of the string, logs a marker only), 0x005BBD20 (RET 4), 0x005BCCA0 (writes the 12-byte vector and the 36-byte
//    matrix, RET 8), 0x005C2BE0 (identity-matrix ctor: writes the 36 bytes): all with scripted results; [this+0x88] is a mock object with slot 1;
//  * g_pSysInterface fixture (sysif.h). EAX compared in full: dtor result on the AL == 0 path, [this+0x88].vf1 result otherwise.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_vf191.cpp"

namespace {
alignas(256) uint8_t entArea[0x400];
alignas(16) uint8_t selfBlk[0x100], subObj[0x20], gBlk[2][0x40];
uint8_t* g_ent[4];
uint8_t* g_geomCur = nullptr;
int g_n177 = 0;
lab::MockVT* g_vtGeomB = nullptr;

void logBytes(const void* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0xB17E0000u | static_cast<uint32_t>(n));
    lab::g_env.log.push_back(h);
}
void fillDw(void* p, size_t n) { for (size_t k = 0; k < n; k += 4) lab::put32(p, k, lab::ret32()); }

uint32_t __fastcall M113(void* self, void*, void* out, uint32_t flag) {
    lab::rec(113, self, flag);
    std::memset(out, static_cast<int>(lab::ret32() & 0xFF), 0x80);               // the whole string object room
    return lab::ret32();
}
uint32_t __fastcall M179A(void* self, void*, uint32_t ref, uint32_t thisv, uint32_t one) {
    lab::rec(1179, self, ref, thisv, one);
    return lab::ret32();
}
uint32_t __fastcall M179B(void* self, void*, uint32_t ref, uint32_t thisv, uint32_t one) {
    lab::rec(2179, self, ref, thisv, one);
    return lab::ret32();
}
uint32_t __fastcall M172(void* self, void*, void* mat, void* vec) {
    lab::rec(172, self);
    logBytes(mat, 36);
    logBytes(vec, 12);
    return lab::ret32();
}
uint32_t __fastcall M177(void* self, void*) {
    lab::rec(177, self);
    const uint32_t r = lab::ret32();
    ++g_n177;
    return lab::u32Of(g_ent[r & 3]);
}
uint32_t __cdecl H192(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(192u, self, eaxIn, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((lab::ret32() & 0xFFFFFF00u) | ((r >> 1) & 1));
}
__declspec(naked) void Mock192() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H192
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H144(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(144u, self, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return ((r >> 1) & 3) == 0 ? 0u : lab::u32Of(g_ent[(r >> 3) & 3]);
}
__declspec(naked) void Mock144() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H144
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall M424330(void* ecx, void*, uint32_t ref) {
    lab::rec(0x00424330, ecx, ref);
    const uint32_t r = lab::ret32();
    g_geomCur = gBlk[r & 1];
    return lab::u32Of(g_geomCur);
}
uint32_t __fastcall M424310(void* ecx, void*, uint32_t thisv) {
    lab::rec(0x00424310, ecx, thisv);
    if ((lab::ret32() & 3) == 0) lab::putp(g_geomCur, 0, g_vtGeomB->slot);          // the saved vtable pointer must still be used for slot 179
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* ecx, void*) {
    lab::rec(0x005B28D0, nullptr);
    std::memset(ecx, static_cast<int>(lab::ret32() & 0xFF), 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5BCCA0(void* ecx, void*, void* mat, void* vec) {
    lab::rec(0x005BCCA0, ecx);
    fillDw(vec, 12);
    fillDw(mat, 36);
    return lab::ret32();
}
uint32_t __fastcall M5C2BE0(void* ecx, void*) {
    lab::rec(0x005C2BE0, nullptr);
    fillDw(ecx, 36);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004793E0, 396, ZItemContainer_vf191) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004793E0;
    for (int k = 0; k < 4; ++k) g_ent[k] = entArea + 0x40 * k;               // ent[0]'s low address byte is 0, the others' are not
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x005BBD20, (void*)&lab::MockU32<0x005BBD20, uint32_t>::fn);
    cm.mock(0x005BCCA0, (void*)&M5BCCA0);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x00479413, 0x00479454, 0x00479474, 0x00479485, 0x0047949C, 0x004794B9, 0x004794D8, 0x0047950A, 0x00479515});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT selfVt, entVt, vtGeomA, vtGeomB, subVt;
    g_vtGeomB = &vtGeomB;
    selfVt.set(177, (void*)&M177);
    selfVt.set(113, (void*)&M113);
    entVt.set(192, (void*)&Mock192);
    entVt.set(144, (void*)&Mock144);
    for (lab::MockVT* v : {&vtGeomA, &vtGeomB}) {
        v->set(113, (void*)&M113);
        v->set(181, (void*)&lab::MockU32<181, uint32_t>::fn);
        v->set(172, (void*)&M172);
    }
    vtGeomA.set(179, (void*)&M179A);
    vtGeomB.set(179, (void*)&M179B);
    subVt.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(entArea, sizeof entArea);
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(subObj, sizeof subObj);
    for (auto& b : gBlk) sc.add(b, sizeof b);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, entArea, sizeof entArea);
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, subObj, sizeof subObj);
        for (auto& b : gBlk) lab::fill(c.rng, b, sizeof b);
        sys.fill(c.rng);
        for (int k = 0; k < 4; ++k) lab::putp(g_ent[k], 0, entVt.slot);
        lab::putp(selfBlk, 0, selfVt.slot);
        lab::putp(selfBlk, 0x88, subObj);
        lab::putp(subObj, 0, subVt.slot);
        for (auto& b : gBlk) lab::putp(b, 0, vtGeomA.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_n177 = 0; return original(selfBlk, a1); }, [&] { g_n177 = 0; return h2::impl::ZItemContainer_vf191(selfBlk, nullptr, a1); });
    }
}
