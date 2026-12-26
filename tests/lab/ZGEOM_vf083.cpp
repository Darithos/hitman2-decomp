// Differential test: ZGEOM_vf083 (0x0043E670) against the original code. Global fixtures (tests/lab/lab.h, sysif.h): 0x006A8C64 (SysIf; +0x98 = the engine object), 0x006A8C58 (the allocator/marker
// object: slot 17 is a NAKED mock that sometimes returns its ENTRY EAX unchanged, i.e. the vtable pointer, like a callee that never writes EAX; its first call can also swap [this+0x10] to another
// owner, so the function's re-read of [this+0x10] after that call is exercised), 0x006A8C7C (the resource manager: slot 15 is a naked mock with 3 stack args that sometimes returns its entry EAX
// (= ref2) and returns 0 about half of the time; slots 17 / 22; null in 1/8 of the cases), 0x006A8C80 (slot 16, 4 args). Direct calls mocked: 0x00424310 (GeomPtrToRef: thiscall, 1 arg),
// 0x005B3060 / 0x005B28D0 (ZString helpers: logged by a HASH of the local string's bytes), 0x004029D0 (cdecl, 1 arg). this.vf113 (&z, 1) writes the whole 0x80-byte local.
// Early exits (global null, [this+0x10] null, [owner+0x1C] null) are driven. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf083.cpp"

namespace {
alignas(16) uint8_t selfBlk[2][0x20], owner[2][0x30], c1[2][0x10], sblk[2][0x20], g58obj[0x40], g7obj[0x40], g80obj[0x40];
void* g_self = nullptr;
void* g_swapTo = nullptr;

bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n = 0x80) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) {
    for (size_t k = 0; k < 8 * 4 && k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32());
    memset(static_cast<uint8_t*>(p) + 32, static_cast<int>(lab::ret32() & 0xFF), n - 32);
}
uint32_t __fastcall M112(void* self, void*, void* str, uint32_t one) {
    lab::rec(113, self, one);
    fillObj(str, 0x80);
    const uint32_t r = lab::ret32();
    return (r % 3) == 0 ? lab::u32Of(str) : lab::ret32();
}
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(self);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
uint32_t __cdecl M4029D0(uint32_t a) {
    lab::rec(0x004029D0, nullptr, a);
    return lab::ret32();
}
// slot 17 of the allocator object (1 stack arg): H17(ecx, eax, a) -- may return its entry EAX; the mark call (a == 0x8F0FFF) may swap [this+0x10]
uint32_t __cdecl H17(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(17, ecxv, a);
    const uint32_t r = lab::ret32();
    if (a == 0x008F0FFFu && g_swapTo) lab::putp(g_self, 0x10, g_swapTo);
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M17() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H17
                                       add  esp, 12
                                       ret  4 } }
// slot 15 of the resource manager (3 stack args)
uint32_t __cdecl H15(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t cc) {
    lab::rec(15, ecxv, a, b, cc);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                          // returns without writing EAX
    const uint32_t r2 = lab::ret32();
    return (r & 6) == 0 ? 0u : r2;
}
__declspec(naked) void M15() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push eax
                                       push ecx
                                       call H15
                                       add  esp, 20
                                       ret  12 } }
} // namespace

LAB_TEST(0x0043E670, 341, ZGEOM_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043E670;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0043E6F4, 0x0043E717, 0x0043E75F, 0x0043E773, 0x0043E77F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT thisVt, g58Vt, g7Vt, g80Vt;
    thisVt.set(113, (void*)&M112);
    g58Vt.set(17, (void*)&M17);
    g7Vt.set(15, (void*)&M15);
    g7Vt.set(17, (void*)&lab::MockU32<17, uint32_t>::fn);
    g7Vt.set(22, (void*)&lab::MockU32<22, uint32_t>::fn);
    g80Vt.set(16, (void*)&lab::MockU32<16, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    for (int k = 0; k < 2; ++k) {
        sc.add(selfBlk[k], sizeof selfBlk[k]);
        sc.add(owner[k], sizeof owner[k]);
        sc.add(c1[k], sizeof c1[k]);
        sc.add(sblk[k], sizeof sblk[k]);
    }
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g58obj, sizeof g58obj);
    sc.globalPtr(0x006A8C7C, g7obj, sizeof g7obj);
    sc.globalPtr(0x006A8C80, g80obj, sizeof g80obj);
    for (int i = 0; i < 6000; ++i) {
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, selfBlk[k], sizeof selfBlk[k]);
            lab::fill(c.rng, owner[k], sizeof owner[k]);
            lab::fill(c.rng, c1[k], sizeof c1[k]);
            lab::fill(c.rng, sblk[k], sizeof sblk[k]);
        }
        lab::fill(c.rng, g58obj, sizeof g58obj);
        lab::fill(c.rng, g7obj, sizeof g7obj);
        lab::fill(c.rng, g80obj, sizeof g80obj);
        sys.fill(c.rng);
        const uint32_t kind = c.rng.u32() % 8;                                 // 0: g7c null, 1: no owner, 2: owner without record, else full path
        const int k = static_cast<int>(c.rng.u32() & 1);
        void* const self = selfBlk[k];
        for (int j = 0; j < 2; ++j) {
            lab::putp(owner[j], 0x1C, c1[j]);
            lab::putp(c1[j], 4, sblk[j]);
        }
        lab::putp(self, 0, thisVt.slot);
        lab::putp(self, 0x10, kind == 1 ? nullptr : owner[k]);
        if (kind == 2) lab::put32(owner[k], 0x1C, 0u);
        lab::putp(g58obj, 0, g58Vt.slot);
        lab::putp(g7obj, 0, g7Vt.slot);
        lab::putp(g80obj, 0, g80Vt.slot);
        sc.globalPtr(0x006A8C7C, kind == 0 ? nullptr : static_cast<void*>(g7obj), kind == 0 ? 0 : sizeof g7obj);
        g_self = self;
        g_swapTo = (c.rng.u32() % 4 == 0) ? static_cast<void*>(owner[1 - k]) : nullptr;      // the mark call changes [this+0x10]
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf083(self, nullptr); });
    }
}
