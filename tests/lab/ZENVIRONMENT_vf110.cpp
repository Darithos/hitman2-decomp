// Differential test: ZENVIRONMENT_vf110 (0x0043A110, RET 4): stream loader. Lab v2. Every direct call of the original is mocked (all E8 sites): the base loader 0x00442B80, the record-type probe
// 0x005BF8E0 (only AL is compared: AL = 2 / 3 / other, junk in the upper bytes), 0x005B3060 (logs its ECX = the vf113 result), the string dtor 0x005B28D0 (logs a hash of the 0x80-byte string
// object it is given), the readers 0x005C0460 / 0x005C0150 (write ONE random dword, zero a third of the time, through the pointer they get: the frame flags A..D and the unused u0..u3; the
// pointer itself is a stack address and is not logged) and the final 0x005BF900 whose result is the function's EAX. Virtual: this->vf9 (an object from g_retPtrs) and the object's vf113
// (NAKED pass-through with EAX = the object pointer at the call: logs ECX, entry EAX and the count, fills the whole 0x80-byte string object it is given, returns its entry EAX half of the time).
//   * 0x005BF900 is a NAKED pass-through that logs its entry EAX (= the 4th flag D in the original) and returns it unchanged, with only AL replaced, or random: the full EAX is compared, so the
//     function must call it with EAX = D exactly like the original (it is a known partial-EAX callee).
//   * Paths: type == 2 (about a third) with the inner type == 3 or not (the second block with vf9 / vf113 and three readers), the flag reads with type == 3 for C and D, and every combination of
//     the four flags zero / non-zero (the flags that are not read stay at their initial 0, A and B are overwritten by the two unconditional readers).
//   The MSVC 6 exception frame of the original (fs:[0]) is real in the original and absent in the reimplementation.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZENVIRONMENT_vf110.cpp"

namespace {
uint32_t Hash80(const void* p) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 0x80; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0u, stream);
    const uint32_t r = lab::ret32();
    uint32_t al;
    switch (r % 10) { case 0: case 1: case 2: al = 2; break; case 3: case 4: case 5: case 6: al = 3; break; case 7: al = 0xFF; break; case 8: al = 1; break; default: al = r >> 24; break; }
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M5B3060(void* ecxv, void*) { lab::rec(0x005B3060u, ecxv); return lab::ret32(); }
uint32_t __fastcall M5B28D0(void* obj, void*) { lab::rec(0x005B28D0u, nullptr, Hash80(obj)); return lab::ret32(); }
uint32_t Dword() { const uint32_t r = lab::ret32(); return (r % 3 == 0) ? 0u : (lab::ret32() | 1u); }
uint32_t __fastcall M5C0460(void* stream, void*, uint32_t* p, uint32_t cnt) { lab::rec(0x005C0460u, stream, cnt); *p = Dword(); return lab::ret32(); }
uint32_t __fastcall M5C0150(void* stream, void*, uint32_t* p, uint32_t cnt) { lab::rec(0x005C0150u, stream, cnt); *p = Dword(); return lab::ret32(); }

uint32_t __cdecl H113(void* self, uint32_t eaxIn, uint32_t* obj, uint32_t cnt) {
    lab::rec(113u, self, eaxIn, cnt);
    for (int i = 0; i < 0x80; i += 4) obj[i / 4] = lab::ret32();                     // the whole 0x80-byte string object
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock113() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H113
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H5BF900(void* stream, uint32_t eaxIn) {
    lab::rec(0x005BF900u, stream, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return eaxIn;
    case 1: return (eaxIn & 0xFFFFFF00u) | (r >> 24);                                  // only AL written
    case 2: return lab::ret32();
    default: return (eaxIn & 0xFFFFFF00u) | 0xFFu;
    }
}
__declspec(naked) void Mock5BF900() {
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0043A110, 462, ZENVIRONMENT_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043A110;
    lab::CallMocks cm;
    cm.mock(0x00442B80, (void*)&lab::MockU32<0x00442B80, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005BF900, (void*)&Mock5BF900);
    cm.sites({0x0043A138, 0x0043A159, 0x0043A187, 0x0043A19A, 0x0043A1A1, 0x0043A1B3, 0x0043A1E2, 0x0043A1F5, 0x0043A203, 0x0043A211, 0x0043A21F, 0x0043A22D, 0x0043A23B,
              0x0043A242, 0x0043A254, 0x0043A25B, 0x0043A26D, 0x0043A2BF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(9, (void*)&lab::MockPtr<9>::fn);
    vtObj.set(113, (void*)&Mock113);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZENVIRONMENT_vf110(self, nullptr, stream); });
    }
    lab::g_retPtrs.clear();
}
