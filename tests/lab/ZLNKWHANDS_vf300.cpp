// Differential test: ZLNKWHANDS_vf300 (0x00483BA0) against the original code. EAX = the result of the stream destructor 0x005B12D0 (a callee result in the original too), compared in full:
// the dtor mock returns a scripted random EAX.
// Direct calls mocked (callmock.h); the local stream object (0x40C4 bytes in the original's frame) is never logged by address (a stack address differs between the original and ours): the
// mocks log a HASH of sampled dwords of it instead (a full-buffer hash is too slow under the single-step trace), and the constructor fills the whole region (R2):
//  * 0x005B1260 (stream ctor, thiscall, no args): memset + random dwords over all 0x40C4 bytes, sample dwords at the interesting offsets;
//  * 0x00424310 (thiscall, 1 stack arg): logs ECX (= the engine object at g_pSysInterface+0x98) and the arg; FULL random EAX (the original pushes the whole EAX on);
//  * 0x005B0A10 (thiscall, 2 stack args): logs the stream hash, the name pointer (the ADDRESS of a global string) and the value; it changes this+0x289 and the vtable pointer of `this`
//    half of the time, because the original reads both AFTER this call (the slot-87 mock tells the two tables apart in the log);
//  * slot 87 (+0x15C, thiscall, 2 stack args: the 16-bit id from this+0x289 zero-extended, &stream): logs this, the id and the stream hash;
//  * 0x005B12D0 (stream dtor, thiscall, no args): logs the stream hash.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block, +0x98 = engine object (tests/lab/sysif.h). The MSVC 6 exception frame (fs:[0]) and the stack probe 0x005A1750 are not
// reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf300.cpp"

namespace {
constexpr size_t kStrm = 0x40C4;
void* g_self = nullptr;
lab::MockVT* g_vtB = nullptr;
bool traceActive() {                                           // TF of the current EFLAGS: set while the original runs under the instruction trace
    uint32_t f;
    __asm {
        pushfd
        pop eax
        mov f, eax
    }
    return (f & 0x100u) != 0;
}
uint32_t strmHash(const void* p) {
    static const uint32_t offs[] = {0x0, 0x4, 0x8, 0x10, 0x4000, 0x4004, 0x4008, 0x4010, 0x40B4, 0x40B8, 0x40BC, 0x40C0};
    uint32_t h = 2166136261u;
    for (uint32_t o : offs) h = (h ^ lab::get32(p, o)) * 16777619u;
    return h;
}
uint32_t __fastcall M5B1260(void* strm, void*) {
    lab::rec(0x005B1260, nullptr);
    const bool tf = traceActive();                              // the rep stos of the memset would be single-stepped one dword at a time: run it untraced (the mock is not under test)
    if (tf) lab::TraceOff();
    memset(strm, static_cast<int>(lab::ret32() & 0xFF), kStrm);
    if (tf) lab::TraceOn();
    static const uint32_t offs[] = {0x0, 0x4, 0x8, 0x10, 0x4000, 0x4004, 0x4008, 0x4010, 0x40B4, 0x40B8, 0x40BC, 0x40C0};
    for (uint32_t o : offs) lab::put32(strm, o, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M424310(void* engine, void*, uint32_t a) {
    lab::rec(0x00424310, engine, a);
    return lab::ret32();
}
uint32_t __fastcall M5B0A10(void* strm, void*, uint32_t name, uint32_t val) {
    lab::rec(0x005B0A10, nullptr, name, val);
    lab::g_env.log.push_back(strmHash(strm));
    if (lab::ret32() & 1) {                                    // change what the original reads afterwards: this+0x289 and the vtable pointer
        lab::put32(g_self, 0x288, lab::ret32());
        lab::put32(g_self, 0x28C, lab::ret32());
        lab::putp(g_self, 0, g_vtB->slot);
    }
    return lab::ret32();
}
uint32_t __fastcall V87(void* self, void*, uint32_t id, void* strm) {
    lab::rec(87, self, id);
    lab::g_env.log.push_back(strmHash(strm));
    return lab::ret32();
}
uint32_t __fastcall V87b(void* self, void*, uint32_t id, void* strm) {
    lab::rec(0x1087, self, id);
    lab::g_env.log.push_back(strmHash(strm));
    return lab::ret32();
}
uint32_t __fastcall M5B12D0(void* strm, void*) {
    lab::rec(0x005B12D0, nullptr);
    lab::g_env.log.push_back(strmHash(strm));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00483BA0, 163, ZLNKWHANDS_vf300) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00483BA0;
    lab::CallMocks cm;
    cm.mock(0x005B1260, (void*)&M5B1260);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x005B0A10, (void*)&M5B0A10);
    cm.mock(0x005B12D0, (void*)&M5B12D0);
    cm.sites({0x00483BC6, 0x00483BEA, 0x00483BF9, 0x00483C26});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtA, vtB;
    vtA.set(87, (void*)&V87);
    vtB.set(87, (void*)&V87b);
    g_vtB = &vtB;
    alignas(16) uint8_t self[0x2A0];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vtA.slot);
        const uint32_t geom = (c.rng.u32() & 3) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom); }, [&] { return h2::impl::ZLNKWHANDS_vf300(self, nullptr, geom); });
    }
}
