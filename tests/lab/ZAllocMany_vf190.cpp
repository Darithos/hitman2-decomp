// Differential test: ZAllocMany_vf190 (0x0042C430) against the original code (RET 0xC; MSVC 6 EH frame, 0x114-byte frame, string helpers, three pointer globals 0x006A8C58 / 0x006A8C5C / 0x006A8C64).
//
// Every callee is mocked except 0x005C09F0 (`mov [ecx],arg`, runs for real). Direct callees (call sites from decomp/lab/0042C430.calls.txt): 0x00424330 (ctx lookup: __thiscall, 1 arg, returns the ctx
// object, null only in cases where the original cannot reach its unchecked `ctx->vf113`), 0x005B3060 / 0x005B28D0 (string helpers). Virtual: ctx slot 113 (hidden buffer = the string temporary on the
// frame: the mock fills its whole 0x80 bytes with scripted data and returns a pointer to a test block; the 0x005B28D0 mock logs a hash of the 0x80 bytes it is handed, so the destructor must get the
// object the constructor call filled), this slots 14 (scribbles this+8 / this+0x3C: the original re-reads them) and 16, g_pSysInterface slot 75 (0x12C, (const char* 0x00684AFC, 0x85 / 0x95), full-EAX
// result; scribbles [g5c+0xC] (another non-zero allocator) and this+0x30), the allocator slot 1 (returns a pointer into `pool`; the function stores/zeroes at pointer-4), g58 slot 7 (NAKED: returns its
// entry EAX (= the record pointer [this+0x30]) half of the time, else a scripted value, so a missing EAX preload shows) and slot 41 (scribbles [this-4]) and the function pointer [g58+8] (NAKED too,
// returns its entry EAX = its own address half of the time). The range [g58+0xC, g58+0x10) is placed around `this` with boundary cases (this == lo, this == hi, lo > this ...).
// Compared: EAX (exactly 1 or 0), the call log, and the post-state of every block including the record block, the pool and the globals' targets.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf190.cpp"

namespace {
struct W {
    uint8_t* arena; uint8_t* self; uint8_t* ctxObj; uint8_t* g58; uint8_t* g5c; uint8_t* alloc[2]; uint8_t (*recs)[0x20]; uint8_t* pool; uint8_t (*str)[0x20];
    uint8_t* engine; lab::SysIf* sys;
    bool allowNullCtx = false;
    uint32_t v75 = 0, v7 = 0, n424330 = 0;
};
W E;

uint32_t __fastcall M424330(void* ctxArg, void*, uint32_t id) {
    lab::rec(0x00424330u, ctxArg, id);
    const uint32_t r = lab::ret32();
    if ((++E.n424330 & 1) == 0)                                         // the second call: only its zero-ness (full EAX) is tested
        return (r % 3 == 0) ? 0u : ((r & 1) ? 0x100u : (lab::ret32() | 1u));
    if (E.allowNullCtx && (r % 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)E.ctxObj;
}
uint32_t __fastcall M5B3060(void* p, void*) { lab::rec(0x005B3060u, p); return lab::ret32(); }
uint32_t __fastcall M5B28D0(void* p, void*) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x80; ++i) h = (h ^ ((const uint8_t*)p)[i]) * 16777619u;
    lab::rec(0x005B28D0u, nullptr, h);
    return lab::ret32();
}
uint32_t __fastcall V113(void* self, void*, uint8_t* buf, uint32_t one) {
    lab::rec(113, self, one);
    memset(buf, (int)(lab::ret32() & 0xFF), 0x80);
    for (int k = 0; k < 6; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return (uint32_t)(uintptr_t)E.str[lab::ret32() % 4];
}
uint32_t __fastcall V14(void* self, void*, void* p) {
    lab::rec(14, self, (uint32_t)(uintptr_t)p);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(self, 8, lab::ret32());
    if ((r & 0x38) == 8) lab::put32(self, 0x3C, lab::ret32());
    if ((r & 0xC0) == 0x40) lab::putp(E.g5c, 0xC, E.alloc[(r >> 8) & 1]);                       // [g5c+0xC] becomes non-zero between the two tests of the original
    return lab::ret32();
}
uint32_t __fastcall V16(void* self, void*, uint32_t a) { lab::rec(16, self, a); return lab::ret32(); }
uint32_t __fastcall V75(void* self, void*, const void* s, uint32_t n) {
    lab::rec(75, self, (uint32_t)(uintptr_t)s, n);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(E.g5c, 0xC, E.alloc[(r >> 3) & 1]);                              // another non-zero allocator
    if ((r & 0x38) == 0x10) lab::putp(E.self, 0x30, (r & 0x40) ? nullptr : (void*)E.recs[(r >> 7) & 1]);   // this+0x30 changes under the original's feet
    return E.v75 == 0 ? lab::ret32() : (r % 3 == 0 ? 0x100u : lab::ret32());
}
uint32_t __fastcall A1(void* self, void*, uint32_t zero) {
    lab::rec(1, self, zero);
    return (uint32_t)(uintptr_t)(E.pool + 8 + 4 * (lab::ret32() % 8));
}
uint32_t __cdecl H7(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(7, self, eaxIn, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (E.v7 == 1 ? 0u : (E.v7 == 2 ? lab::ret32() | 1u : (r & 2 ? 0u : lab::ret32())));
}
__declspec(naked) void M7() {                                   // __thiscall(ECX = g58 object, [esp+4] = this), RET 4; entered with EAX = [this+0x30]
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H7
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall V41(void* self, void*, uint32_t a) {
    lab::rec(41, self, a);
    const uint32_t r = lab::ret32();
    lab::put32(E.self, (uint32_t)-4, (r & 1) ? lab::ret32() : 0u);
    return lab::ret32();
}
uint32_t __cdecl HFn(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(0xF0F0F0F0u, (const void*)(uintptr_t)ecx, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MFn() {                                  // plain RET, ECX = this; entered with EAX = its own address
    __asm {
        push eax
        push ecx
        call HFn
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0042C430, 811, ZAllocMany_vf190) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);              // RET 0xC
    const Fn original = (Fn)0x0042C430;
    lab::MockVT vtSelf, vtCtx, vtG58, vtAlloc;
    vtSelf.set(14, (void*)&V14); vtSelf.set(16, (void*)&V16);
    vtCtx.set(113, (void*)&V113);
    vtG58.set(7, (void*)&M7); vtG58.set(41, (void*)&V41);
    vtAlloc.set(1, (void*)&A1);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0042C487, 0x0042C4CA, 0x0042C4DE, 0x0042C531, 0x0042C548, 0x0042C5FF});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t arena[0x200];
    alignas(16) uint8_t ctxObj[0x40], g58[0x40], g5c[0x40], alloc0[0x20], alloc1[0x20];
    alignas(16) uint8_t recs[2][0x20];
    alignas(16) uint8_t pool[0x100];
    alignas(16) uint8_t str[4][0x20];
    lab::SysIf sys;
    sys.vt.set(75, (void*)&V75);
    E.arena = arena; E.self = arena + 0x40; E.ctxObj = ctxObj; E.g58 = g58; E.g5c = g5c; E.alloc[0] = alloc0; E.alloc[1] = alloc1; E.recs = recs; E.pool = pool; E.str = str; E.sys = &sys;

    lab::Scene sc;
    sc.add(arena, sizeof arena); sc.add(ctxObj, sizeof ctxObj); sc.add(alloc0, sizeof alloc0); sc.add(alloc1, sizeof alloc1);
    sc.add(recs, sizeof recs); sc.add(pool, sizeof pool); sc.add(str, sizeof str);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    sc.globalPtr(0x006A8C5C, g5c, sizeof g5c);
    sys.declare(sc);

    static const uint32_t modes[] = {0, 1, 1, 2, 2, 3, 4, 4, 5, 6, 7, 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x39, 0x3A, 0x3C, 0x3F, 0x40, 0x101, 0x7FFFFFFFu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena); lab::fill(c.rng, ctxObj, sizeof ctxObj); lab::fill(c.rng, g58, sizeof g58); lab::fill(c.rng, g5c, sizeof g5c);
        lab::fill(c.rng, alloc0, sizeof alloc0); lab::fill(c.rng, alloc1, sizeof alloc1); lab::fill(c.rng, recs, sizeof recs); lab::fill(c.rng, pool, sizeof pool); lab::fill(c.rng, str, sizeof str);
        sys.fill(c.rng);
        uint8_t* const self = E.self;
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(ctxObj, 0, vtCtx.slot);
        lab::putp(g58, 0, vtG58.slot);
        lab::putp(alloc0, 0, vtAlloc.slot); lab::putp(alloc1, 0, vtAlloc.slot);
        lab::putp(g5c, 0xC, c.rng.below(5) == 0 ? nullptr : (void*)(c.rng.coin() ? alloc0 : alloc1));
        const uint32_t selfAddr = (uint32_t)(uintptr_t)self;
        lab::put32(g58, 0x8, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)&MFn);
        switch (c.rng.below(6)) {                                                   // the range [lo, hi) around `this`
            case 0: lab::put32(g58, 0xC, selfAddr); lab::put32(g58, 0x10, selfAddr + 1); break;              // this == lo, this < hi
            case 1: lab::put32(g58, 0xC, selfAddr - 4); lab::put32(g58, 0x10, selfAddr); break;              // this == hi (excluded)
            case 2: lab::put32(g58, 0xC, selfAddr + 1); lab::put32(g58, 0x10, selfAddr + 100); break;        // lo > this
            case 3: lab::put32(g58, 0xC, selfAddr - 100); lab::put32(g58, 0x10, selfAddr + 100); break;      // inside
            case 4: lab::put32(g58, 0xC, selfAddr - 100); lab::put32(g58, 0x10, selfAddr - 50); break;       // above hi
            default: break;                                                                                  // random (rarely inside)
        }
        // object fields
        uint32_t f8 = c.rng.u32() & ~0xDu;
        f8 |= c.rng.coin() ? 1u : 0u; f8 |= c.rng.coin() ? 4u : 0u; f8 |= c.rng.coin() ? 8u : 0u;
        lab::put32(self, 8, f8);
        uint32_t f20 = c.rng.u32();
        switch (c.rng.below(4)) { case 0: f20 |= 1u; break; case 1: f20 &= ~1u; break; case 2: f20 = (f20 & ~5u) | (c.rng.coin() ? 4u : 0u); break; default: break; }
        lab::put32(self, 0x20, f20);
        lab::put32(self, 0x30, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)recs[c.rng.below(2)]);
        if (c.rng.below(3) == 0) lab::put32(self, (uint32_t)-4, 0);                  // the header dword before the object
        const uint32_t mode = c.rng.below(6) == 0 ? c.rng.u32() : modes[c.rng.below(sizeof modes / sizeof modes[0])];
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        // ctx may only be null where the original cannot reach its unchecked ctx->vf113 (path 1/2 need d == 0, [this+0x20] & 1 and mode != 4 / != 1)
        E.allowNullCtx = ((f8 & 4) != 0) || ((f20 & 1) == 0) || mode == 4 || mode == 1;
        E.v75 = c.rng.below(3);
        E.v7 = c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(), [&] { E.n424330 = 0; return original(self, mode, a2, a3); }, [&] { E.n424330 = 0; return h2::impl::ZAllocMany_vf190(self, nullptr, mode, a2, a3); });
    }
}
