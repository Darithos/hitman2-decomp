// Differential test: ZIKLNKOBJ_vf218 (0x00470BB0) against the original code. The result is a float in ST0 (FLD of a dword the property-stream callee wrote), compared as a float;
// the original's EAX at its RET is the destructor chain's leftover (not a defined value) and is not compared. Run it at FNLAB_PC=24/53/64 (x87 precision control).
// Direct calls mocked (callmock.h); the local stream object (0x40C4 bytes in the original's frame) is never logged by address (it is a stack address that differs between the original and
// ours): the mocks log a HASH of sampled dwords of it instead (a full-buffer hash is too slow under the single-step trace), and the constructor mock fills the whole region:
//  * 0x005B1260 (stream ctor, thiscall, no args): random dwords every 0x100 bytes over the whole 0x40C4-byte region (the original's frame room) plus the sample dwords at the interesting offsets;
//  * 0x005BF0F0 (thiscall, 1 stack arg): logs ECX (= this+8) and the arg, returns the mock object that the original dereferences unchecked (vtable read ONCE, before the 0x004206E0 call);
//  * 0x004206E0 (thiscall, 4 stack args, RET 16): FULL random EAX (the original pushes the whole EAX as an argument of the virtual call). Half of the time it swaps the vtable pointer of
//    the mock object for a second table whose slot 70 is a trap: a version that re-reads the vtable after this call logs 0xBAD0BAD0;
//  * virtual slot 70 (thiscall, 3 stack args): logs the id and a hash of the stream object;
//  * 0x005B0DD0 (thiscall, 2 stack args = name, out pointer; RET 8): logs the stream hash and the OUT slot's value at call time (0: the original zeroes it first), then writes 8 random bytes
//    into the out slot (the original has 8 bytes of room before the stream object); the result float is that dword;
//  * 0x005B12D0 (stream dtor, thiscall, no args): logs the stream hash.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block, +0x98 = engine object (tests/lab/sysif.h), logged as ECX of 0x004206E0. The MSVC 6 exception frame (fs:[0]) and the stack
// probe 0x005A1750 are not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKLNKOBJ_vf218.cpp"

namespace {
constexpr size_t kStrm = 0x40C4;
void* g_obj = nullptr;
lab::MockVT* g_vt2 = nullptr;
uint32_t strmHash(const void* p) {
    static const uint32_t offs[] = {0x0, 0x4, 0x8, 0x10, 0x4000, 0x4004, 0x4008, 0x4010, 0x40B4, 0x40B8, 0x40BC, 0x40C0};
    uint32_t h = 2166136261u;
    for (uint32_t o : offs) h = (h ^ lab::get32(p, o)) * 16777619u;
    return h;
}
uint32_t __fastcall M5B1260(void* strm, void*) {
    lab::rec(0x005B1260, nullptr);
    for (size_t k = 0; k + 4 <= kStrm; k += 0x100) lab::put32(strm, k, lab::ret32());      // strided over the whole region (a full fill is too slow under the single-step trace)
    lab::put32(strm, kStrm - 4, lab::ret32());
    static const uint32_t offs[] = {0x0, 0x4, 0x8, 0x10, 0x4000, 0x4004, 0x4008, 0x4010, 0x40B4, 0x40B8, 0x40BC, 0x40C0};
    for (uint32_t o : offs) lab::put32(strm, o, lab::ret32());
    return lab::ret32();
}
void* __fastcall M5BF0F0(void* ecx, void*, uint32_t a) {
    lab::rec(0x005BF0F0, ecx, a);
    return g_obj;
}
uint32_t __fastcall M4206E0(void* engine, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, engine, a, b, d, e);
    if (lab::ret32() & 1) lab::putp(g_obj, 0, g_vt2->slot);
    return lab::ret32();
}
uint32_t __fastcall V70(void* self, void*, uint32_t id, void* strm, uint32_t z) {
    lab::rec(70, self, id, z);
    lab::g_env.log.push_back(strmHash(strm));
    return lab::ret32();
}
uint32_t __fastcall M5B0DD0(void* strm, void*, uint32_t name, void* out) {
    lab::rec(0x005B0DD0, nullptr, name);
    lab::g_env.log.push_back(strmHash(strm));
    lab::g_env.log.push_back(lab::get32(out, 0));
    lab::put32(out, 0, lab::ret32());
    lab::put32(out, 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B12D0(void* strm, void*) {
    lab::rec(0x005B12D0, nullptr);
    lab::g_env.log.push_back(strmHash(strm));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00470BB0, 201, ZIKLNKOBJ_vf218) {
    typedef float(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00470BB0;
    lab::CallMocks cm;
    cm.mock(0x005B1260, (void*)&M5B1260);
    cm.mock(0x005BF0F0, (void*)&M5BF0F0);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x005B0DD0, (void*)&M5B0DD0);
    cm.mock(0x005B12D0, (void*)&M5B12D0);
    cm.sites({0x00470BD7, 0x00470BEC, 0x00470C19, 0x00470C3D, 0x00470C59});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt1, vt2;
    vt1.set(70, (void*)&V70);                                   // vt2 keeps the trap in every slot
    g_obj = obj;
    g_vt2 = &vt2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt1.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf218(self, nullptr); });
    }
}
