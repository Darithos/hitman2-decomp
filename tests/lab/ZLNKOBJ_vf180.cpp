// Differential test: ZLNKOBJ_vf180 (0x0047C6B0) against the original code. Lab v2 + global fixture (g_pSysInterface, read three times: tests/lab/sysif.h):
//   sys slot 49 (0xC4), __thiscall(&zs, name), RET 8: logs (this, name), writes the WHOLE 0x80-byte ZString local with scripted dwords (R2) and returns either &zs or a pad block pointer
//   0x005B3060 (c_str helper, ECX = the slot-49 result) / 0x005B28D0 (ZString destructor on the local): log a HASH of the local's bytes, not its stack address
//   engine+0x40: zero a third of the time (the original then calls this.vf9 and returns 0)
//   0x004DFA10 (__cdecl alloc 0x2C): non-zero scripted value (a quarter of the time it REWRITES engine+0x40: the third read of that field is a re-read)
//   0x005C93E0 (helper ctor, thiscall, no args): returns one of two test objects (the real one returns its ECX); a quarter of the time it rewrites engine+0x40 and this[8]->+0x68
//   helper object slot 4 (0x10), args (out, str, v, w): logs them, returns a FULL random EAX whose AL is zero about half of the time (only AL is tested; AL == 0 -> slot 0 (1) and result 0)
//   helper object slot 0, this slot 9: logged mocks
// The FULL EAX is compared (0 or the helper object). The MSVC 6 exception frame (fs:[0]) is not reproduced.
// Allocation failure: the original continues with ESI = 0 and faults at `mov edx,[esi]` (0x0047C774, and again at 0x0047C78E when the helper's slot 4 returns AL = 0): page 0 cannot be mapped,
// so on a few iterations the ORIGINAL runs ALONE with a vectored handler that emulates those two loads (edx = the helper's vtable); the reimplementation mirrors it (same null load, i.e. the
// same access violation in the game) and is not run there.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf180.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t hashZs(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x80; i += 4) h = (h ^ lab::get32(p, i)) * 16777619u;
    return h;
}
lab::SysIf* g_sys = nullptr;
uint8_t* g_self = nullptr;
uint8_t* g_pad = nullptr;
uint8_t* g_obj[2] = {nullptr, nullptr};
uint8_t* g_blk8 = nullptr;
bool g_failAlloc = false;
volatile bool g_armed = false;
void* g_objVt = nullptr;

void pokeProc() {
    if (g_sys && (lab::ret32() & 3) == 0) lab::put32(g_sys->engine, 0x40, lab::ret32() | 1u);
}
uint32_t __fastcall M49(void* self, void*, uint32_t zs, uint32_t name) {
    lab::rec(49, self, name);
    void* const z = reinterpret_cast<void*>(static_cast<uintptr_t>(zs));
    for (size_t k = 0; k < 0x80; k += 4) lab::put32(z, k, lab::ret32());
    return (lab::ret32() & 1) ? zs : lab::u32Of(g_pad);
}
uint32_t __fastcall M5B3060(void* ecx, void*) {
    lab::rec(0x005B3060, nullptr);
    if (onStack(ecx)) { lab::g_env.log.push_back(0x57AC0000u); lab::g_env.log.push_back(hashZs(ecx)); }
    else lab::g_env.log.push_back(lab::u32Of(ecx));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* ecx, void*) {
    lab::rec(0x005B28D0, nullptr);
    lab::g_env.log.push_back(hashZs(ecx));
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    pokeProc();
    if (g_failAlloc) return 0u;
    return r | 2u;
}
uint32_t __fastcall M5C93E0(void* self, void*) {
    lab::rec(0x005C93E0, self);
    const uint32_t r = lab::ret32();
    pokeProc();
    if (g_blk8 && (lab::ret32() & 3) == 0) lab::put32(g_blk8, 0x68, lab::ret32());
    return lab::u32Of(g_obj[r & 1]);
}
uint32_t __fastcall M4(void* self, void*, uint32_t out, uint32_t str, uint32_t v, uint32_t w) {
    lab::rec(4, self, out, str, v, w);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 1) ? (r & 0xFFFFFF00u) : (r | 1u);
}
LONG CALLBACK NullVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (cx->Eip == 0x0047C774 || cx->Eip == 0x0047C78E) {                  // mov edx,[esi] with esi = 0
        cx->Edx = static_cast<DWORD>(reinterpret_cast<uintptr_t>(g_objVt));
        cx->Eip += 2;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x0047C6B0, 277, ZLNKOBJ_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047C6B0;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005C93E0, (void*)&M5C93E0);
    cm.sites({0x0047C707, 0x0047C71D, 0x0047C737, 0x0047C754});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t self[0x80], blk8[0x80], name[0x20], outb[0x20], pad[0x80], objA[0x40], objB[0x40];
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(9, (void*)&lab::MockU32<9>::fn);
    vtObj.set(4, (void*)&M4);
    vtObj.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::SysIf sys;
    sys.vt.set(49, (void*)&M49);
    g_sys = &sys; g_self = self; g_pad = pad; g_obj[0] = objA; g_obj[1] = objB; g_blk8 = blk8; g_objVt = vtObj.slot;
    PVOID veh = AddVectoredExceptionHandler(1, NullVeh);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk8, sizeof blk8);
    sc.add(name, sizeof name);
    sc.add(outb, sizeof outb);
    sc.add(pad, sizeof pad);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk8, sizeof blk8);
        lab::fill(c.rng, name, sizeof name);
        lab::fill(c.rng, outb, sizeof outb);
        lab::fill(c.rng, pad, sizeof pad);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 8, blk8);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        if (c.rng.below(4) == 0) name[0] = 0; else if (name[0] == 0) name[0] = 'Z';
        const bool noProc = c.rng.below(3) == 0;
        lab::put32(sys.engine, 0x40, noProc ? 0u : (c.rng.u32() | 1u));
        const uint32_t seed = c.rng.u32();
        void* const nm = name; void* const ob = outb;
        g_failAlloc = false;
        // allocation failure on every 50th iteration (needs the proc field non-zero and a non-empty name): the original alone, see the header
        if (i % 50 == 7 && !noProc && name[0] != 0) {
            g_failAlloc = true;
            sc.save();
            lab::g_env.reset(seed);
            g_armed = true;
            lab::Orig(c, [&] { return original(self, lab::u32Of(nm), lab::u32Of(ob)); });
            g_armed = false;
            sc.restore();
            ++c.cases;
            g_failAlloc = false;
            continue;
        }
        lab::Both(c, sc, seed, [&] { return original(self, lab::u32Of(nm), lab::u32Of(ob)); }, [&] { return h2::impl::ZLNKOBJ_vf180(self, nullptr, lab::u32Of(nm), lab::u32Of(ob)); });
    }
    RemoveVectoredExceptionHandler(veh);
    g_sys = nullptr; g_self = nullptr; g_blk8 = nullptr;
}
