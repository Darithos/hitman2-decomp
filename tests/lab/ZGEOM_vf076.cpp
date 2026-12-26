// Differential test: ZGEOM_vf076 (0x0043DA50) against the original code (RET 4; EAX has four different exits; string instructions; global pointer g_pSysInterface).
//
// World: this (+8, +0x10) -> rec0/rec1 (+8) -> list0/list1 (vtable: slot 18 = fill `it`, slot 21 = next handle-cell pointer or 0 (bounded: N non-zero results, then 0), mocks scribble this->0x10 so
// the original's re-reads show). Direct callees mocked (call sites from decomp/lab/0043DA50.calls.txt): 0x005BDBA0 (r: AL == 0 with a non-zero rest, or AL != 0), 0x0040D7D0 (handle -> one of three
// objects or null), 0x005BF8E0 (AL == 0xFF or not, junk above), 0x005BF8D0 (called twice: [stream+8] read pointer into `src`, then +len, len = 0 / 1..3 / 4 / 5.. / 40), 0x005BF900 (result ignored),
// 0x004DFA10 (__cdecl: the allocation: a buffer in `dst`, or overlapping the source at small distances in BOTH directions: forward rep movsd/movsb must smear exactly like the original).
// The global chain g_pSysInterface->0x98->0x4->0x4 (sysif.h fixture; every link may be null on the first read) has an object with vtable slot 5 (a NAKED pass-through that returns its ENTRY EAX
// (the receiver) half of the time, else a scripted value; it scribbles the chain so the second read is a different object) and slot 1 (one stack argument = the new buffer).
// Compared: the full EAX, the call log (every mock logs its `this` / arguments) and the post-state of all blocks (the copies, obj+0x38, the dword stored at obj+0x5E).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf076.cpp"

namespace {
struct W {
    uint8_t* self; uint8_t* rec[2]; uint8_t* list[2]; uint8_t (*obj)[0x80]; uint8_t (*cell)[8];
    uint8_t* src; uint8_t* dst; uint8_t* stm; lab::SysIf* sys; uint8_t* X[2]; uint8_t* Y[2];
    uint32_t calls21 = 0, n21 = 0, calls8d0 = 0, esi = 0, lenWanted = 0;
};
W E;
constexpr int kObj = 3, kCell = 4;

void scribbleThis() {
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0 && lab::get32(E.rec[(r >> 3) & 1], 8) != 0) lab::putp(E.self, 0x10, E.rec[(r >> 3) & 1]);      // the original never null-checks the re-read this->0x10->0x8
}
uint32_t __fastcall M5BDBA0(void* self, void*) {
    lab::rec(0x005BDBA0u, self);
    const uint32_t r = lab::ret32();
    static const uint32_t z[] = {0, 0x100, 0xAB00, 0xFFFFFF00u, 0x12345600u};
    if (r % 4 == 0) return z[(r >> 4) % 5];
    return (lab::ret32() | 1u) & ~0u;                               // AL != 0 (bit 0 set)
}
void __fastcall L18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();               // the whole 12-byte room
    scribbleThis();
}
uint32_t __fastcall L21(void* self, void*, uint32_t* it) {
    lab::rec(21, self);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    ++E.calls21;
    scribbleThis();
    if (E.calls21 > E.n21) return 0;
    return (uint32_t)(uintptr_t)E.cell[lab::ret32() % kCell];
}
uint32_t __fastcall M40D7D0(void* handle, void*) {
    lab::rec(0x0040D7D0u, handle);
    const uint32_t r = lab::ret32();
    if (r % 5 == 0) return 0;
    return (uint32_t)(uintptr_t)E.obj[(r >> 3) % kObj];
}
uint32_t __fastcall M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0u, self);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? ((lab::ret32() & 0xFFFFFF00u) | 0xFFu) : (((lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 0xFE)) | ((r >> 2) & 1 ? 1u : 0u));
}
uint32_t __fastcall M5BF8D0(void* self, void*) {
    lab::rec(0x005BF8D0u, self);
    ++E.calls8d0;
    if (E.calls8d0 & 1) {
        E.esi = (uint32_t)(uintptr_t)(E.src + (lab::ret32() % 16));
        return E.esi;
    }
    static const uint32_t lens[] = {0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 16, 17, 31, 32, 33, 40, 45};
    const uint32_t len = lens[lab::ret32() % (sizeof lens / sizeof lens[0])];
    return E.esi + len;
}
uint32_t __fastcall M5BF900(void* self, void*) {
    lab::rec(0x005BF900u, self);
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return (uint32_t)(uintptr_t)(E.dst + (lab::ret32() % 8));
    static const int deltas[] = {1, 2, 3, 4, 5, 7, 8, 12, 16, 20, 0, 0};
    int d = deltas[lab::ret32() % 12];
    if (lab::ret32() & 1) d = -d;
    return E.esi + (uint32_t)d;                                     // overlapping the source, either direction (a few cases land outside `src`: it is padded on both sides)
}
// slot 5 of the chain object: naked, plain RET, no stack argument; entered with EAX = ECX = the receiver
uint32_t __cdecl H5(void* self, uint32_t eaxIn) {
    lab::rec(5, self, eaxIn);
    const uint32_t r = lab::ret32();
    const uint32_t out = (r & 1) ? eaxIn : lab::ret32();
    if ((r & 6) == 2) { lab::putp(E.sys->engine, 4, E.X[1]); lab::putp(E.X[1], 4, E.Y[1]); }   // the chain changes under the original's feet
    return out;
}
__declspec(naked) void M5Chain() {
    __asm {
        push eax
        push ecx
        call H5
        add  esp, 8
        ret
    }
}
void __fastcall M1Chain(void* self, void*, void* buf) {
    lab::rec(1, self, buf);
}
} // namespace

LAB_TEST(0x0043DA50, 274, ZGEOM_vf076) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                    // RET 4
    const Fn original = (Fn)0x0043DA50;
    lab::MockVT vtL, vtY;
    vtL.set(18, (void*)&L18);
    vtL.set(21, (void*)&L21);
    vtY.set(5, (void*)&M5Chain);
    vtY.set(1, (void*)&M1Chain);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&M5BDBA0);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF8D0, (void*)&M5BF8D0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x0043DA60, 0x0043DAB7, 0x0043DAC6, 0x0043DACF, 0x0043DAD6, 0x0043DAE2});
    // 0x0040D7D0 is called at 0x0043DAA2
    cm.sites({0x0043DAA2});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t rec0[0x20], rec1[0x20], list0[0x20], list1[0x20];
    alignas(16) uint8_t obj[kObj][0x80];
    alignas(16) uint8_t cell[kCell][8];
    alignas(16) uint8_t srcPad[0x180];                                   // source = srcPad + 0x40.. so that overlapping destinations stay inside the block
    alignas(16) uint8_t dst[0x80];
    alignas(16) uint8_t stm[0x40];
    alignas(16) uint8_t X0[0x20], X1[0x20], Y0[0x20], Y1[0x20];
    lab::SysIf sys;
    E.self = self; E.rec[0] = rec0; E.rec[1] = rec1; E.list[0] = list0; E.list[1] = list1; E.obj = obj; E.cell = cell;
    E.src = srcPad + 0x60; E.dst = dst; E.stm = stm; E.sys = &sys; E.X[0] = X0; E.X[1] = X1; E.Y[0] = Y0; E.Y[1] = Y1;

    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(rec0, sizeof rec0); sc.add(rec1, sizeof rec1); sc.add(list0, sizeof list0); sc.add(list1, sizeof list1);
    sc.add(obj, sizeof obj); sc.add(cell, sizeof cell); sc.add(srcPad, sizeof srcPad); sc.add(dst, sizeof dst); sc.add(stm, sizeof stm);
    sc.add(X0, sizeof X0); sc.add(X1, sizeof X1); sc.add(Y0, sizeof Y0); sc.add(Y1, sizeof Y1);
    sys.declare(sc);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, rec0, sizeof rec0); lab::fill(c.rng, rec1, sizeof rec1);
        lab::fill(c.rng, list0, sizeof list0); lab::fill(c.rng, list1, sizeof list1); lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, cell, sizeof cell); lab::fill(c.rng, srcPad, sizeof srcPad); lab::fill(c.rng, dst, sizeof dst); lab::fill(c.rng, stm, sizeof stm);
        lab::fill(c.rng, X0, sizeof X0); lab::fill(c.rng, X1, sizeof X1); lab::fill(c.rng, Y0, sizeof Y0); lab::fill(c.rng, Y1, sizeof Y1);
        sys.fill(c.rng);
        lab::putp(list0, 0, vtL.slot); lab::putp(list1, 0, vtL.slot);
        lab::putp(Y0, 0, vtY.slot); lab::putp(Y1, 0, vtY.slot);
        lab::putp(rec0, 8, list0); lab::putp(rec1, 8, list1);
        lab::putp(self, 0x10, c.rng.coin() ? rec0 : rec1);
        if (c.rng.below(8) == 0) lab::put32(rec0, 8, 0);                  // Z == 0 (the `return rec` exit) on this record
        if (c.rng.below(8) == 0) lab::put32(rec1, 8, 0);
        // the global chain: engine+4 -> X -> (+4) Y; null links on some iterations
        lab::putp(sys.engine, 4, X0); lab::putp(X0, 4, Y0); lab::putp(X1, 4, Y1);
        const uint32_t k = c.rng.below(10);
        if (k == 0) lab::put32(sys.engine, 4, 0);
        else if (k == 1) lab::put32(X0, 4, 0);
        E.n21 = c.rng.below(5) == 0 ? 0 : 1 + c.rng.below(4);
        const uint32_t seed = c.rng.u32();
        auto reset = [] { E.calls21 = 0; E.calls8d0 = 0; E.esi = 0; };
        lab::Both(c, sc, seed, [&] { reset(); return original(self, stm); }, [&] { reset(); return h2::impl::ZGEOM_vf076(self, nullptr, stm); });
    }
}
