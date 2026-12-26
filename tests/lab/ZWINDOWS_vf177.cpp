// Differential test: ZWINDOWS_vf177 (0x004BD180) against the original code, called through lab::EaxThunk (entry EAX = K: with a null object the original returns K with AL = 0).
// Global fixture: 0x006A8C64 (lab::SysIf). 0x00424310 (GeomPtrToRef) is mocked: it returns a random full EAX and sometimes sets the "done" byte res->0x10 (so the first test exits at once).
// this->vf72 (3 stack args, RET 0xC) logs its arguments and sometimes sets res->0x10 (ends the loop; forced once the call log is long). The chain objects (three mock objects sharing one
// vtable) answer vf9 (the next object, always non-null: the original dereferences it at once) and vf115 (RET 4: a naked EAX pass-through that sometimes returns its entry EAX unchanged /
// only AL / a full value; AL = 0 ends the walk). The upper 24 bits of the returned EAX come from the last vf115 result (or from the 0x00424310 result), so the full EAX proves the thunk.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf177.cpp"

namespace {
uint8_t* g_res = nullptr;
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        case 4: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        default: return lab::ret32() | 1u;
    }
}
uint32_t __cdecl HV1(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a) {
    lab::rec(id, ecxv, a);
    return Out(eaxIn);
}
uint32_t __cdecl HV3(void* ecxv, uint32_t /*eaxIn*/, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(id, ecxv, a, b, d);
    uint8_t* res = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(d));
    if (lab::ret32() % 4 == 0 || lab::g_env.log.size() > 400) res[0x10] = static_cast<uint8_t>(1u + lab::ret32() % 255u);
    return lab::ret32();
}
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                       push 115
                                       push edx
                                       push eax
                                       push ecx
                                       call HV1
                                       add  esp, 20
                                       ret  4 } }
__declspec(naked) void M72() { __asm { push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push 72
                                      push edx
                                      push eax
                                      push ecx
                                      call HV3
                                      add  esp, 28
                                      ret  12 } }
uint32_t __fastcall M424310(void* self, void*, uint32_t a) {
    lab::rec(0x00424310, self, a);
    const uint32_t r = lab::ret32();
    if (r % 5 == 0) g_res[0x10] = static_cast<uint8_t>(1u + lab::ret32() % 255u);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BD180, 121, ZWINDOWS_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    lab::EaxThunk th(0x004BD180);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x004BD1A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t res[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    alignas(16) uint8_t objC[0x80];
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(72, (void*)&M72);
    vtObj.set(9, (void*)&lab::MockPtr<9>::fn);                                          // the next object: never null
    vtObj.set(115, (void*)&M115);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(res, sizeof res);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(objC, sizeof objC);
    sys.declare(sc);
    lab::g_retPtrs = {objA, objB, objC};
    g_res = res;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, res, sizeof res);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, objC, sizeof objC);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::putp(objC, 0, vtObj.slot);
        void* obj = c.rng.below(6) == 0 ? nullptr : (c.rng.coin() ? (void*)objA : (c.rng.coin() ? (void*)objB : (void*)objC));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, res, obj); }, [&] { return h2::impl::ZWINDOWS_vf177(self, k, res, obj); });
    }
    lab::g_retPtrs.clear();
}
