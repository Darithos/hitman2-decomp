// Differential test: ZGEOM_vf112 (0x0043C450) against the original code. Chain of mock blocks: this+8 -> blk8 (+0x50 -> X, or null), X+0x54 -> obj54 (mock vtable, slot 112 = +0x1C0, args
// (out, full flag dword)). Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h) -> engine object at +0x98 whose dword +0xAD8 is driven equal / different to X+0x54 (the original skips the
// virtual call and the first string round when they match). The flag is a dword whose LOW BYTE alone gates the compare (upper bits random: `test dl,dl`).
// Direct calls mocked (callmock.h):
//  * 0x005B2980 (ZString(const char*), thiscall, 1 arg): writes the WHOLE 0x80-byte string local with scripted dwords (R2: the original's frame has exactly that room), logs the argument;
//  * 0x005B2C70 (operator=, thiscall, 1 arg = the source string): logs a HASH OF THE SOURCE BYTES (the stack frames differ) and stores that hash into the destination (the caller's `out`
//    block), so the post-state shows which local was passed;
//  * 0x005B28D0 (~ZString): logs the hash, returns a scripted value (the EAX of the function).
// The MSVC 6 exception frame of the original is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf112.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t hashObj(const void* p, size_t n = 0x80) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's bytes
void logObj(const void* p) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(hashObj(p));
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t __fastcall M5B2980(void* self, void*, uint32_t arg) {
    lab::rec(0x005B2980, nullptr, arg);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2C70(void* self, void*, void* src) {
    lab::rec(0x005B2C70, self);
    logObj(src);
    lab::put32(self, 0, hashObj(src));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043C450, 244, ZGEOM_vf112) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0043C450;
    lab::CallMocks cm;
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2C70, (void*)&M5B2C70);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0043C4BA, 0x0043C4D1, 0x0043C4E5, 0x0043C4F5, 0x0043C50F, 0x0043C526});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt54;
    vt54.set(112, (void*)&lab::MockU32<112, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blk8[0x60];
    alignas(16) uint8_t xo[0x60];
    alignas(16) uint8_t obj54[0x20];
    alignas(16) uint8_t out[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk8, sizeof blk8);
    sc.add(xo, sizeof xo);
    sc.add(obj54, sizeof obj54);
    sc.add(out, sizeof out);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk8, sizeof blk8);
        lab::fill(c.rng, xo, sizeof xo);
        lab::fill(c.rng, obj54, sizeof obj54);
        lab::fill(c.rng, out, sizeof out);
        sys.fill(c.rng);
        lab::putp(self, 8, blk8);
        lab::putp(blk8, 0x50, c.rng.below(6) ? (void*)xo : nullptr);          // X present most of the time
        lab::putp(xo, 0x54, obj54);
        lab::putp(obj54, 0, vt54.slot);
        const uint32_t k = c.rng.below(4);
        uint32_t flag = c.rng.u32();
        if (k < 2) flag &= ~0xFFu;                                           // low byte zero (upper bits random): the global is consulted
        else if (k == 2) flag = (flag & ~0xFFu) | (1u + c.rng.below(255));   // low byte non-zero
        else flag = c.rng.below(2) ? 0u : (flag | 0x100u) & ~0xFFu;          // all-zero / only upper bits set
        // engine+0xAD8: the same pointer as X+0x54 half of the time (the skip branch), else something else (also off by one bit)
        const uint32_t pick = c.rng.below(4);
        lab::put32(sys.engine, 0xAD8, pick < 2 ? lab::u32Of(obj54) : pick == 2 ? (lab::u32Of(obj54) ^ (1u << c.rng.below(32))) : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, flag); }, [&] { return h2::impl::ZGEOM_vf112(self, nullptr, out, flag); });
    }
}
