// Differential test: ZHITMAN2_vf393 (0x00519BD0) against the original code (RET 4; MSVC 6 EH frame, a 0x4148-byte frame reserved with the real __chkstk call, string builder, g_pSysInterface).
//
// Every callee is mocked (the call at 0x00519BEA is the real __chkstk and runs for real). The pointers into the original's stack frame (outVal at frame+0x10, the string object S at +0x14, the string
// builder at +0x94) are not comparable between stacks, so the mocks log RELATIVE offsets (the address handed to scene-com slot 34, i.e. &outVal, is the anchor and also defines the frame end = outVal +
// 0x4148) and WRITE THE WHOLE ROOM above the pointer they are given (R2: memset + random dwords: outVal's callee fills all 0x4148 bytes, the builder methods all bytes up to the frame end, the string
// ctor 0x80 bytes). The string-object mocks log a hash of the 0x80 bytes of S: the object destroyed / assigned must be the one constructed. The vf71 mock logs (outVal VALUE, r, &builder relative).
// Mocks: 0x00422270 (-> scene com object with slot 34 = (const char*, &outVal) RET 8), 0x005B2B40 (strlen: zero / non-zero full EAX), 0x005B3060, 0x00619070 (__cdecl, 2 args), the builder 0x005B1260 /
// 0x005B0B20 / 0x005B0990 / 0x005B0AE0 / 0x005B12D0, strings 0x005B2980 / 0x005B2B60 / 0x005B28D0, 0x004206E0 (4 args, RET 0x10; it scribbles this's vtable pointer (the original read it BEFORE the
// call: vf71 must be taken from the old vtable) and [hitObj+0xA4]), and `this` slot 71 (3 args, RET 0xC; two vtables). EAX of the function: the 0x005B12D0 mock's random full EAX, the strlen mock's
// non-zero EAX, or 0: compared in full. hitObj is null / one of two blocks, equal to [this+0xB7D] about half of the time; [hitObj+0xA4] is zero or a string pointer.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf393.cpp"

namespace {
struct W {
    uint8_t* self; uint8_t* hit[2]; uint8_t* obj; uint8_t* strs; lab::MockVT* vtB;
    uintptr_t p0 = 0, end = 0;
};
W E;
uint32_t rel(const void* p) { return E.p0 ? (uint32_t)((uintptr_t)p - E.p0) : 0xFFFFFFFFu; }
void room(void* p, size_t cap = 0x4148) {            // the first 0x20 bytes in full (S is hashed over them), then a stride and the LAST dword of the room (a smaller local array in the reimplementation is hit by it)
    if (!E.end || (uintptr_t)p < E.p0 || (uintptr_t)p >= E.end) return;
    size_t n = E.end - (uintptr_t)p;
    if (n > cap) n = cap;
    size_t k = 0;
    for (; k + 4 <= n && k < 0x20; k += 4) lab::put32(p, k, lab::ret32());
    for (; k + 4 <= n; k += 0x400) lab::put32(p, k, lab::ret32());
    if (n >= 4) lab::put32(p, n - 4, lab::ret32());
}
uint32_t hash80(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x20; ++i) h = (h ^ ((const uint8_t*)p)[i]) * 16777619u;
    return h;
}
uint32_t __fastcall M422270(void* eng, void*) {
    lab::rec(0x00422270u, eng);
    return (uint32_t)(uintptr_t)E.obj;
}
uint32_t __fastcall V34(void* self, void*, const void* name, uint8_t* outVal) {
    E.p0 = (uintptr_t)outVal; E.end = E.p0 + 0x4148;
    lab::rec(34, self, (uint32_t)(uintptr_t)name);
    room(outVal);
    lab::put32(outVal, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B2B40(void* p, void*) {
    lab::rec(0x005B2B40u, p);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall M5B3060(void* p, void*) { lab::rec(0x005B3060u, p); return lab::ret32(); }
uint32_t __cdecl M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall M5B1260(void* b, void*) { lab::rec(0x005B1260u, nullptr, rel(b)); room(b); return lab::ret32(); }
uint32_t __fastcall M5B0B20(void* b, void*, uint32_t a1, uint32_t a2) {
    lab::rec(0x005B0B20u, nullptr, rel(b), a1, a2);
    room(b);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(E.hit[(r >> 3) & 1], 0xA4, (r & 0x40) ? nullptr : (void*)(E.strs + 0x20 * ((r >> 7) % 3)));      // [hitObj+0xA4] changes: the original re-reads it
    return lab::ret32();
}
uint32_t __fastcall M5B0990(void* b, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x005B0990u, nullptr, rel(b), a1, a2, a3);
    room(b);
    return lab::ret32();
}
uint32_t __fastcall M5B0AE0(void* b, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x005B0AE0u, nullptr, rel(b), a1, a2, a3);
    room(b);
    return lab::ret32();
}
uint32_t __fastcall M5B12D0(void* b, void*) { lab::rec(0x005B12D0u, nullptr, rel(b)); room(b); return lab::ret32(); }
uint32_t __fastcall M5B2980(void* s, void*, uint32_t p) {
    lab::rec(0x005B2980u, nullptr, rel(s), p);
    room(s, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2B60(void* dst, void*, const void* s) {
    lab::rec(0x005B2B60u, dst, hash80(s));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* s, void*) {
    lab::rec(0x005B28D0u, nullptr, rel(s), hash80(s));
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* eng, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x004206E0u, eng, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(E.self, 0, E.vtB->slot);             // this's vtable changes under the original's feet (it loaded it BEFORE this call)
    return lab::ret32();
}
uint32_t __fastcall V71A(void* self, void*, uint32_t outv, uint32_t r, uint8_t* b) { lab::rec(71, self, outv, r, rel(b)); return lab::ret32(); }
uint32_t __fastcall V71B(void* self, void*, uint32_t outv, uint32_t r, uint8_t* b) { lab::rec(7171, self, outv, r, rel(b)); return lab::ret32(); }
} // namespace

LAB_TEST(0x00519BD0, 549, ZHITMAN2_vf393) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                    // RET 4
    const Fn original = (Fn)0x00519BD0;
    lab::MockVT vtA, vtB, vtObj;
    vtA.set(71, (void*)&V71A);
    vtB.set(71, (void*)&V71B);
    vtObj.set(34, (void*)&V34);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x005B2B40, (void*)&M5B2B40);
    cm.mock(0x005B1260, (void*)&M5B1260);
    cm.mock(0x005B0B20, (void*)&M5B0B20);
    cm.mock(0x005B0990, (void*)&M5B0990);
    cm.mock(0x005B0AE0, (void*)&M5B0AE0);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x005B12D0, (void*)&M5B12D0);
    cm.sites({0x00519C00, 0x00519C3E, 0x00519C45, 0x00519C56, 0x00519C6A, 0x00519C99, 0x00519CB3, 0x00519CC7, 0x00519CE2, 0x00519CF9, 0x00519D10, 0x00519D20, 0x00519D38,
              0x00519D48, 0x00519D72, 0x00519D90, 0x00519DA8, 0x00519DB8, 0x00519DCF});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t hit0[0x100], hit1[0x100];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t strs[0x80];
    lab::SysIf sys;
    E.self = self; E.hit[0] = hit0; E.hit[1] = hit1; E.obj = obj; E.strs = strs; E.vtB = &vtB;

    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(hit0, sizeof hit0); sc.add(hit1, sizeof hit1); sc.add(obj, sizeof obj); sc.add(strs, sizeof strs);
    sys.declare(sc);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, hit0, sizeof hit0); lab::fill(c.rng, hit1, sizeof hit1);
        lab::fill(c.rng, obj, sizeof obj); lab::fill(c.rng, strs, sizeof strs);
        sys.fill(c.rng);
        lab::putp(self, 0, vtA.slot);
        lab::putp(obj, 0, vtObj.slot);
        for (uint8_t* h : {hit0, hit1}) lab::putp(h, 0xA4, c.rng.below(4) == 0 ? nullptr : (void*)(strs + 0x20 * c.rng.below(3)));
        void* hitObj;
        switch (c.rng.below(5)) { case 0: hitObj = nullptr; break; case 1: case 2: hitObj = hit0; break; default: hitObj = hit1; break; }
        switch (c.rng.below(5)) {                                         // [this+0xB7D] (unaligned dword)
            case 0: case 1: lab::putp(self, 0xB7D, hitObj); break;       // equal: the early-out checks
            case 2: lab::put32(self, 0xB7D, 0); break;
            default: lab::putp(self, 0xB7D, c.rng.coin() ? hit0 : hit1); break;
        }
        const uint32_t seed = c.rng.u32();
        auto reset = [] { E.p0 = 0; E.end = 0; };
        lab::Both(c, sc, seed, [&] { reset(); return original(self, hitObj); },
                  [&] { reset(); return h2::impl::ZHITMAN2_vf393(self, nullptr, hitObj); });
    }
}
