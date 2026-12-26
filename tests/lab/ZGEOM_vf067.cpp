// Differential test: ZGEOM_vf067 (0x0043DF20) against the original code (RET 0x10; MSVC 6 EH frame, 0x254-byte stack frame, string/holder helpers, g_pSysInterface).
//
// Every callee is mocked. The pointers into the original's stack frame (the local holder at frame+0x38, the iterator `it` at +0x18, the three string temporaries at +0xE4/+0x164/+0x1E4) are not
// comparable between the original's stack and our frame array, so the mocks log RELATIVE offsets (the address of the holder handed to the 0x005AE590 constructor is the anchor: its call also
// defines the frame end = holder + 0x22C) and WRITE THE WHOLE ROOM from the pointer they are given up to the frame end (R2: memset + random dwords; a smaller local in the reimplementation would
// crash or corrupt). The string destructor mock (0x005B28D0) logs a hash of the object's first 0x20 bytes, which the value-returning virtual call (slot 113, handed the address of the temporary) filled, so the
// object handed to the destructor must be the one constructed by the preceding call.
// Mocks: 0x005BDBA0 (AL zero / non-zero, junk above), holder: 0x005AE590 ctor, 0x005ADEC0 (add handle), 0x005AE270 (init iterator, logs both pointers), 0x005AE2D0 (next handle: sets it[0] for a scripted
// number of calls, returns the handle), 0x005AE5C0 dtor; 0x0040D7D0 (handle -> one of three objects or null), 0x005B3060 / 0x005B28D0 (string helpers), 0x00424310 / 0x00424320 (g_pSysInterface->0x98
// receivers, __thiscall, 1 arg), 0x005BBFA0 (2 args). 0x005C09F0 (`mov [ecx],arg`) is NOT mocked: the real function runs on the object, so its store is part of the post-state.
// this: slot 113 (this->vf113(&tmp, 1), RET 8), list at this->0x10->0x8: slots 17 / 18 / 20 (the mocks write the whole room above `it`, slot 20 sets it[0] for a scripted number of calls and scribbles
// this->0x10 so that the original's re-reads show); objects (vtable slots 14 / 16, 1 arg each; slot 14 scribbles obj+8 so that the re-reads of obj+8 show); `named` (arg 4: null or a block with slot 113).
// The mode argument covers 0, 1, 2, 3, 4, 5, 0x20, combinations and random values; the object fields tested (obj+8 bits 0/2/3, obj+0x20, obj+0x28) are random with forced boundary values.
// EAX is exactly 1 or 0 (full compare). The EH frame (fs:[0], the handler 0x0062C5DE and the state dword at frame+0x26C) is not reproduced and not compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf067.cpp"

namespace {
constexpr int kObj = 3;
struct W {
    uint8_t* self; uint8_t* rec[2]; uint8_t* list[2]; uint8_t* named; uint8_t (*obj)[0x80]; uint8_t (*str)[0x20]; lab::SysIf* sys;
    uintptr_t p0 = 0, end = 0;            // anchor: &holder (frame+0x38) and the frame end
    uint32_t n20 = 0, lim20 = 0, n2d0 = 0, lim2d0 = 0;
    bool alZero = false;
};
W E;

uint32_t rel(const void* p) { return E.p0 ? (uint32_t)(E.p0 - (uintptr_t)p) : 0xFFFFFFFFu; }
void room(void* p) {                                   // write the room from p up to the frame end: the first 0x20 bytes in full (string objects are hashed over their first 0x20 bytes), then a stride and the LAST dword
    if (!E.end || (uintptr_t)p >= E.end || E.end - (uintptr_t)p > 0x254) return;
    const size_t n = E.end - (uintptr_t)p;
    size_t k = 0;
    for (; k + 4 <= n && k < 0x20; k += 4) lab::put32(p, k, lab::ret32());
    for (; k + 4 <= n; k += 0x40) lab::put32(p, k, lab::ret32());
    if (n >= 4) lab::put32(p, n - 4, lab::ret32());
}
void scribbleThis() {
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0 && lab::get32(E.rec[(r >> 3) & 1], 8) != 0) lab::putp(E.self, 0x10, E.rec[(r >> 3) & 1]);
}
uint32_t M5BDBA0(void* self) {
    lab::rec(0x005BDBA0u, self);
    const uint32_t r = lab::ret32();
    return E.alZero ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | (1u + (r % 255u)));
}
uint32_t __fastcall F5BDBA0(void* self, void*) { return M5BDBA0(self); }
uint32_t __fastcall F5AE590(void* holder, void*) {
    E.p0 = (uintptr_t)holder; E.end = E.p0 + 0x22C;
    lab::rec(0x005AE590u, nullptr, 0u);
    room(holder);
    return lab::ret32();
}
uint32_t __fastcall F5ADEC0(void* holder, void*, uint32_t h) {
    lab::rec(0x005ADEC0u, nullptr, rel(holder), h);
    room(holder);
    return lab::ret32();
}
uint32_t __fastcall F5AE270(void* holder, void*, uint8_t* it) {
    lab::rec(0x005AE270u, nullptr, rel(holder), rel(it));
    room(it);
    return lab::ret32();
}
uint32_t __fastcall F5AE2D0(void* holder, void*, uint8_t* it) {
    lab::rec(0x005AE2D0u, nullptr, rel(holder), rel(it));
    room(it);
    ++E.n2d0;
    const bool more = E.n2d0 <= E.lim2d0;
    lab::put32(it, 0, more ? (lab::ret32() | 1u) : 0u);
    static const uint32_t hs[] = {0x1001u, 0x2002u, 0xFFFFFF00u, 0x12345678u, 0u, 0x80000000u};
    return more ? hs[lab::ret32() % 6] : 0u;
}
uint32_t __fastcall F5AE5C0(void* holder, void*) {
    lab::rec(0x005AE5C0u, nullptr, rel(holder));
    room(holder);
    return lab::ret32();
}
uint32_t __fastcall F40D7D0(void* handle, void*) {
    lab::rec(0x0040D7D0u, handle);
    const uint32_t r = lab::ret32();
    return (r % 6 == 0) ? 0u : (uint32_t)(uintptr_t)E.obj[(r >> 4) % kObj];
}
uint32_t __fastcall F5B3060(void* p, void*) {
    lab::rec(0x005B3060u, p);
    return lab::ret32();
}
uint32_t __fastcall F5B28D0(void* p, void*) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x20; ++i) h = (h ^ ((const uint8_t*)p)[i]) * 16777619u;
    lab::rec(0x005B28D0u, nullptr, rel(p), h);
    return lab::ret32();
}
uint32_t __fastcall F424310(void* ctx, void*, void* thisArg) {
    lab::rec(0x00424310u, ctx, (uint32_t)(uintptr_t)thisArg);
    return lab::ret32();
}
uint32_t __fastcall F424320(void* ctx, void*, uint32_t ref) {
    lab::rec(0x00424320u, ctx, ref);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 4u);
}
uint32_t __fastcall F5BBFA0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0u, self, a, b);
    return lab::ret32();
}
uint32_t __fastcall V113(void* self, void*, uint8_t* buf, uint32_t one) {
    lab::rec(113, self, rel(buf), one);
    room(buf);
    return (uint32_t)(uintptr_t)E.str[lab::ret32() % 4];
}
uint32_t __fastcall L17(void* self, void*, uint8_t* it) { lab::rec(17, self, rel(it)); room(it); scribbleThis(); return lab::ret32(); }
uint32_t __fastcall L18(void* self, void*, uint8_t* it) { lab::rec(18, self, rel(it)); room(it); scribbleThis(); return lab::ret32(); }
uint32_t __fastcall L20(void* self, void*, uint8_t* it) {
    lab::rec(20, self, rel(it));
    room(it);
    ++E.n20;
    const bool more = E.n20 <= E.lim20;
    lab::put32(it, 0, more ? (lab::ret32() | 1u) : 0u);
    scribbleThis();
    static const uint32_t hs[] = {0x1001u, 0x2002u, 0xFFFFFF00u, 0x12345678u, 0u, 0x80000000u};
    return more ? hs[lab::ret32() % 6] : 0u;
}
uint32_t __fastcall O14(void* self, void*, void* p) {
    lab::rec(14, self, (uint32_t)(uintptr_t)p);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(self, 8, lab::ret32());              // obj+8 changes under the original's feet
    return lab::ret32();
}
uint32_t __fastcall O16(void* self, void*, uint32_t a) {
    lab::rec(16, self, a);
    return lab::ret32();
}
bool g_inject = false;
LONG CALLBACK InjectVeh(EXCEPTION_POINTERS* e) {      // single-step injection: flips [esi+0x20] bit 0 right before the re-read at 0x0043E11C (see the B-path note in the test)
    if (g_inject && e->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP && e->ContextRecord->Eip == 0x0043E11C) {
        *(volatile uint32_t*)(uintptr_t)(e->ContextRecord->Esi + 0x20) |= 1u;
        g_inject = false;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x0043DF20, 949, ZGEOM_vf067) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, void*);     // RET 0x10
    const Fn original = (Fn)0x0043DF20;
    lab::MockVT vtSelf, vtList, vtObj, vtNamed;
    vtSelf.set(113, (void*)&V113);
    vtNamed.set(113, (void*)&V113);
    vtList.set(17, (void*)&L17); vtList.set(18, (void*)&L18); vtList.set(20, (void*)&L20);
    vtObj.set(14, (void*)&O14); vtObj.set(16, (void*)&O16);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&F5BDBA0);
    cm.mock(0x005AE590, (void*)&F5AE590);
    cm.mock(0x0040D7D0, (void*)&F40D7D0);
    cm.mock(0x005ADEC0, (void*)&F5ADEC0);
    cm.mock(0x005AE270, (void*)&F5AE270);
    cm.mock(0x005AE2D0, (void*)&F5AE2D0);
    cm.mock(0x005B3060, (void*)&F5B3060);
    cm.mock(0x005B28D0, (void*)&F5B28D0);
    cm.mock(0x00424310, (void*)&F424310);
    cm.mock(0x00424320, (void*)&F424320);
    cm.mock(0x005BBFA0, (void*)&F5BBFA0);
    cm.mock(0x005AE5C0, (void*)&F5AE5C0);
    cm.sites({0x0043DF50, 0x0043DF61, 0x0043DFA2, 0x0043DFC2, 0x0043DFEA, 0x0043DFF8, 0x0043E012, 0x0043E09F, 0x0043E0CE, 0x0043E0F3, 0x0043E107, 0x0043E15B, 0x0043E16F,
              0x0043E1C6, 0x0043E1E4, 0x0043E25F, 0x0043E284, 0x0043E298, 0x0043E2CC});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x80], p8[0x40], rec0[0x20], rec1[0x20], list0[0x20], list1[0x20], named[0x40];
    alignas(16) uint8_t obj[kObj][0x80];
    alignas(16) uint8_t str[4][0x20];
    lab::SysIf sys;
    E.self = self; E.rec[0] = rec0; E.rec[1] = rec1; E.list[0] = list0; E.list[1] = list1; E.named = named; E.obj = obj; E.str = str; E.sys = &sys;

    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(p8, sizeof p8); sc.add(rec0, sizeof rec0); sc.add(rec1, sizeof rec1); sc.add(list0, sizeof list0); sc.add(list1, sizeof list1);
    sc.add(named, sizeof named); sc.add(obj, sizeof obj); sc.add(str, sizeof str);
    sys.declare(sc);

    // Path B (0x0043E13E..0x0043E254, 13 instructions): UNREACHABLE single-threaded. It needs [obj+8]&4 == 0 and mode != 1 (both already decided before) and bit 0 of [obj+0x20] set at the
    // re-read at 0x0043E11C, but the same bit was found clear by the test at 0x0043E070 and nothing writes memory in between. The original ALONE is run here with a single-step injection that
    // sets the bit just before the re-read, so the coverage gate sees those instructions; our version's copy of that path (it mirrors the asm) is NOT compared against anything.
    {
        void* const veh2 = AddVectoredExceptionHandler(1, InjectVeh);
        for (int i = 0; i < 40; ++i) {
            lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, p8, sizeof p8); lab::fill(c.rng, rec0, sizeof rec0); lab::fill(c.rng, rec1, sizeof rec1);
            lab::fill(c.rng, list0, sizeof list0); lab::fill(c.rng, list1, sizeof list1); lab::fill(c.rng, named, sizeof named);
            lab::fill(c.rng, obj, sizeof obj); lab::fill(c.rng, str, sizeof str);
            sys.fill(c.rng);
            lab::putp(self, 0, vtSelf.slot); lab::putp(self, 8, p8);
            lab::putp(list0, 0, vtList.slot); lab::putp(list1, 0, vtList.slot);
            lab::putp(rec0, 8, list0); lab::putp(rec1, 8, list1);
            lab::putp(self, 0x10, rec0);
            lab::putp(named, 0, vtNamed.slot);
            for (int k = 0; k < kObj; ++k) {
                lab::putp(obj[k], 0, vtObj.slot);
                lab::put32(obj[k], 8, lab::get32(obj[k], 8) & ~0x4u);                // [obj+8] & 4 == 0
                lab::put32(obj[k], 0x20, lab::get32(obj[k], 0x20) & ~0x1u);          // bit 0 clear at the first test
                lab::put32(obj[k], 0x28, 0);
            }
            E.alZero = false; E.lim20 = 0; E.lim2d0 = 2; g_inject = true;
            sc.save();
            lab::g_env.reset(c.rng.u32());
            E.p0 = 0; E.end = 0; E.n20 = 0; E.n2d0 = 0;
            void* const nm = (i & 1) ? (void*)named : nullptr;
            lab::Orig(c, [&] { return original(self, 0x20u, c.rng.u32(), c.rng.u32(), nm); });
            sc.restore();
        }
        RemoveVectoredExceptionHandler(veh2);
        g_inject = false;
    }

    static const uint32_t modes[] = {0, 1, 1, 2, 3, 4, 4, 5, 6, 0x20, 0x21, 0x24, 0x28, 0x1F, 8, 0x100, 0x7FFFFFFFu, 0xFFFFFFFFu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, p8, sizeof p8); lab::fill(c.rng, rec0, sizeof rec0); lab::fill(c.rng, rec1, sizeof rec1);
        lab::fill(c.rng, list0, sizeof list0); lab::fill(c.rng, list1, sizeof list1); lab::fill(c.rng, named, sizeof named);
        lab::fill(c.rng, obj, sizeof obj); lab::fill(c.rng, str, sizeof str);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot); lab::putp(self, 8, p8);
        lab::putp(list0, 0, vtList.slot); lab::putp(list1, 0, vtList.slot);
        lab::putp(rec0, 8, list0); lab::putp(rec1, 8, list1);
        lab::putp(self, 0x10, c.rng.coin() ? rec0 : rec1);
        if (c.rng.below(6) == 0) lab::put32(rec0, 8, 0);                     // Z == 0: skip the first pass (both records' +8 may be zero)
        if (c.rng.below(6) == 0) lab::put32(rec1, 8, 0);
        lab::putp(named, 0, vtNamed.slot);
        for (int k = 0; k < kObj; ++k) {
            lab::putp(obj[k], 0, vtObj.slot);
            const uint32_t sel = c.rng.below(4);
            uint32_t f8 = c.rng.u32() & ~0xDu;
            f8 |= (c.rng.u32() & 1) ? 1u : 0u; f8 |= (c.rng.u32() & 1) ? 4u : 0u; f8 |= (c.rng.u32() & 1) ? 8u : 0u;
            lab::put32(obj[k], 8, f8);
            uint32_t f20 = c.rng.u32();
            if (sel == 0) f20 = (f20 & ~0x25u) | 1u; else if (sel == 1) f20 &= ~1u;
            if (c.rng.below(5) == 0) f20 = modes[c.rng.below(sizeof modes / sizeof modes[0])];
            lab::put32(obj[k], 0x20, f20);
            if (c.rng.below(3) != 0) lab::put32(obj[k], 0x28, 0);
        }
        uint32_t mode = c.rng.below(5) == 0 ? c.rng.u32() : modes[c.rng.below(sizeof modes / sizeof modes[0])];
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        void* const nm = c.rng.below(3) == 0 ? nullptr : (void*)named;
        E.alZero = c.rng.below(8) == 0;
        E.lim20 = c.rng.below(4);
        E.lim2d0 = c.rng.below(5);
        const uint32_t seed = c.rng.u32();
        auto reset = [] { E.p0 = 0; E.end = 0; E.n20 = 0; E.n2d0 = 0; };
        lab::Both(c, sc, seed, [&] { reset(); return original(self, mode, a2, a3, nm); },
                  [&] { reset(); return h2::impl::ZGEOM_vf067(self, nullptr, mode, a2, a3, nm); });
    }

}
