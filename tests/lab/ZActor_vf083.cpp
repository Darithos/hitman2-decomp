// Differential test: ZActor_vf083 (0x00464770) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block (tests/lab/sysif.h): +0x98 the engine object whose +0xAD8
// holds a mock com object (slot 144 = +0x240), +0x189C a mock object (slot 32 = +0x80) or null, +0x38 the dword that is copied to this+0x55C.
// Direct calls and virtual slots mocked (callmock.h / MockVT):
//  * 0x00480710, 0x00424330, 0x00424310: logged thiscalls with scripted results; 0x00422270 returns the mock scene com object (slot 34 = +0x88, args (0x006864A8, &local): the mock writes the
//    WHOLE 0x84-byte frame region (R2) after logging that the out-variable was zeroed by the caller);
//  * this slots 352 / 353 / 9 and the com2 slot 144: NAKED mocks that sometimes return their ENTRY EAX unchanged (like real callees may), 0 or a random value; the results are tested /
//    dereferenced / passed on, so the original's EAX at each call (r1, r2, the vtable pointer, the system interface pointer) must be reproduced; slot 9 returns a mock record whose +4 is a
//    name pointer or 0 (-> the default string 0x00684A94) or its entry EAX (the vtable pointer, whose +4 is readable);
//  * 0x005B2980 (ZString ctor) writes the WHOLE 0x80-byte string (R2) and logs its argument; 0x005B2B60 / 0x005B28D0 log a HASH OF THE STRING'S BYTES instead of its stack address (the frames
//    of the two runs differ); the destructor result (the function's EAX) is scripted.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced. The `this+0x55C == sys+0x38` identity guard is a self-assignment no-op that cannot be driven separately.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf083.cpp"

namespace {
alignas(16) uint8_t g_zs[2][0x20];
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
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }

uint32_t __fastcall S34(void* self, void*, uint32_t a, void* p) {
    lab::rec(34, self, a, lab::get32(p, 0));
    fillObj(p, 0x84);                                          // the callee may write the whole frame region
    return lab::ret32();
}
uint32_t __cdecl H352(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(352, ecxv, a);
    const uint32_t r = lab::ret32();
    switch (r & 3) { case 0: return 0u; case 1: return lab::ret32(); default: return eaxIn; }
}
__declspec(naked) void M352() {                                // __thiscall(ecx, 1 stack arg), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H352
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H353(void* ecxv, uint32_t eaxIn) {
    lab::rec(353, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) { case 0: return 0u; case 1: return lab::ret32() | 1u; default: return eaxIn; }
}
__declspec(naked) void M353() {                                // __thiscall, no stack args
    __asm {
        push eax
        push ecx
        call H353
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H144(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(144, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M144() {                                // __thiscall(ecx, 2 stack args), RET 8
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
uint32_t __cdecl H9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_zs[0]));
        case 1: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_zs[1]));
        default: return eaxIn;
    }
}
__declspec(naked) void M9() {                                  // __thiscall, no stack args
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M5B2980(void* self, void*, uint32_t arg) {
    lab::rec(0x005B2980, nullptr, arg);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2B60(void* self, void*, void* src) {
    lab::rec(0x005B2B60, self);
    logObj(src);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00464770, 358, ZActor_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00464770;
    lab::CallMocks cm;
    cm.mock(0x00480710, (void*)&lab::MockU32<0x00480710>::fn);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0046478F, 0x0046479F, 0x004647D2, 0x0046483F, 0x0046488B, 0x004648A6, 0x004648BA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtThis, vtCom, vtO, vtC2;
    vtThis.set(352, (void*)&M352);
    vtThis.set(353, (void*)&M353);
    vtThis.set(354, (void*)&lab::MockU32<354, uint32_t>::fn);
    vtThis.set(375, (void*)&lab::MockU32<375, uint32_t>::fn);
    vtThis.set(9, (void*)&M9);
    vtCom.set(34, (void*)&S34);
    vtO.set(32, (void*)&lab::MockU32<32, uint32_t>::fn);
    vtC2.set(144, (void*)&M144);
    alignas(16) uint8_t obj[2][0x700];
    alignas(16) uint8_t com[0x40], objO[0x40], com2[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(com, sizeof com);
    sc.add(objO, sizeof objO);
    sc.add(com2, sizeof com2);
    sc.add(g_zs[0], sizeof g_zs[0]);
    sc.add(g_zs[1], sizeof g_zs[1]);
    sys.declare(sc);
    lab::g_retPtrs = {com};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, objO, sizeof objO);
        lab::fill(c.rng, com2, sizeof com2);
        lab::fill(c.rng, g_zs[0], sizeof g_zs[0]);
        lab::fill(c.rng, g_zs[1], sizeof g_zs[1]);
        if (c.rng.u32() & 1) lab::put32(g_zs[0], 4, 0u);                 // empty name -> the default string
        lab::put32(g_zs[1], 4, c.rng.u32() | 1u);
        lab::putp(com, 0, vtCom.slot);
        lab::putp(objO, 0, vtO.slot);
        lab::putp(com2, 0, vtC2.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x189C, (c.rng.u32() & 1) ? (void*)objO : nullptr);
        lab::putp(sys.engine, 0xAD8, com2);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, vtThis.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf083(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
