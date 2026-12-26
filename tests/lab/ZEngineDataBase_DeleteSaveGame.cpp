// Differential test: ZEngineDataBase_DeleteSaveGame (0x0041C6A0) against the original code. Global fixtures: 0x006A8C64 (g_pSysInterface) -> lab::SysIf block whose vtable slot 48 (+0xC0)
// is mocked; 0x006A8C60 (g_pSysFile) -> a mock object whose vtable slots 22 (+0x58) and 13 (+0x34) are mocked.
// Direct calls mocked (callmock.h):
//  * sys slot 48 (one stack arg = the ZString local): writes the WHOLE 0x80-byte string (R2) and returns its argument most of the time (like the real 0x004146C0) or another block;
//  * 0x005B3060 / 0x005B28D0 (thiscall, no stack args): log a HASH OF THE STRING'S BYTES instead of the (stack) address; 0x005B3060 returns a scripted data pointer;
//  * 0x005A1407 (sprintf, __cdecl, 5 args (buf, fmt, s, slot, i)): logs everything but the (stack) buffer, whose WHOLE 0x400 bytes it fills with scripted dwords;
//  * sysfile slot 22 (one arg, the buffer: logged as a HASH OF every 4th dword) with a scripted result (dead in the original);
//  * sysfile slot 13 (two args (buffer hash, 0)): returns a random FULL EAX whose AL is non-zero about a quarter of the time: the function's EAX keeps bits 8..31 of that result and
//    replaces AL (0 or 1), so the full 32 bits are compared and all three loop passes / the early exits are driven.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_DeleteSaveGame.cpp"

namespace {
alignas(16) uint8_t g_alt[0x80];
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's dwords (the frames of the original and of ours differ). The original runs under single-step
// tracing, so the hash walks dwords and, for the 0x400-byte path buffer, only every 4th dword (a wrong pointer still hashes different random content).
void logObj(const void* p, size_t n = 0x80, size_t stride = 1) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    const uint32_t* q = static_cast<const uint32_t*>(p);
    for (size_t i = 0; i < n / 4; i += stride) h = (h ^ q[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
// scripted dwords from one random value (cheap under single-step tracing)
void fillObj(void* p, size_t n) {
    uint32_t s = lab::ret32();
    uint32_t* q = static_cast<uint32_t*>(p);
    for (size_t k = 0; k < n / 4; ++k) { s = s * 1664525u + 1013904223u; q[k] = s; }
}
uint32_t __fastcall M48(void* self, void*, void* out) {
    lab::rec(48, self);
    fillObj(out, 0x80);
    const uint32_t r = lab::ret32();
    return (r & 3) ? lab::u32Of(out) : lab::u32Of(g_alt);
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
uint32_t __cdecl M5A1407(void* buf, uint32_t fmt, uint32_t s, uint32_t a, uint32_t b) {
    lab::rec(0x005A1407, nullptr, fmt, s, a, b);
    fillObj(buf, 0x400);                                           // the WHOLE 0x400-byte buffer
    return lab::ret32();
}
uint32_t __fastcall M22(void* self, void*, void* buf) {
    lab::rec(22, self);
    logObj(buf, 0x400, 4);
    return lab::ret32();
}
uint32_t __fastcall M13(void* self, void*, void* buf, uint32_t flag) {
    lab::rec(13, self, flag);
    logObj(buf, 0x400, 4);
    const uint32_t r = lab::ret32();
    const uint32_t al = ((lab::ret32() & 3) == 0) ? ((lab::ret32() & 0xFFu) | 1u) : 0u;
    return (r & 0xFFFFFF00u) | al;
}
} // namespace

LAB_TEST(0x0041C6A0, 214, ZEngineDataBase_DeleteSaveGame) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041C6A0;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005A1407, (void*)&M5A1407);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0041C6F2, 0x0041C705, 0x0041C71C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtFile;
    vtFile.set(22, (void*)&M22);
    vtFile.set(13, (void*)&M13);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t file[0x40];
    lab::SysIf sys;
    sys.vt.set(48, (void*)&M48);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_alt, sizeof g_alt);
    sc.globalPtr(0x006A8C60, file, sizeof file);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_alt, sizeof g_alt);
        lab::fill(c.rng, file, sizeof file);
        sys.fill(c.rng);
        lab::putp(file, 0, vtFile.slot);
        const uint32_t slot = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, slot); }, [&] { return h2::impl::ZEngineDataBase_DeleteSaveGame(self, nullptr, slot); });
    }
}
