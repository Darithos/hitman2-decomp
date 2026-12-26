// Differential test: ZEngineDataBase_GetTextureData (0x0041DB10) against the original code. Global fixture: 0x006A8C60 (g_pSysFile) -> a mock object with a MockVT (slot 23 = +0x5C, five stack args).
// Direct calls mocked (callmock.h):
//  * 0x0041D0F0 (CalcCacheFileName, thiscall(this, out, const char*), RET 8): logs this and the name pointer (the ADDRESS of the global string 0x0068455C), writes the WHOLE 0x80-byte string
//    local (R2: the original's frame is exactly that) with scripted dwords; result dead;
//  * 0x005B3060 / 0x005B28D0 (thiscall, no stack args): log a HASH OF THE STRING'S BYTES instead of its (stack) address, so passing the wrong object shows up; 0x005B3060 returns a scripted
//    data pointer that must arrive as the first argument of the file-system call; the 0x005B28D0 result is scripted and is the function's EAX (compared in full: the destructor result
//    is stack junk in the real game, here a mock value);
//  * 0x00422CF0 (SetAllocSequencePercent, thiscall, 3 stack args, RET 12, float in ST0 (MockF32); the original pops it with `fstp st0`): logs this and the three arguments;
//  * g_pSysFile slot 23 (five stack args (name, p1, p2, 0, 0)): logged, scripted result (dead in the original).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GetTextureData.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's bytes (the frames of the original and of ours differ)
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
// 0x0041D0F0 (CalcCacheFileName, __thiscall(this, MYSTR* out, const char* name), RET 8): builds a string in the caller's 0x80-byte local
uint32_t __fastcall M41D0F0(void* self, void*, void* out, uint32_t name) {
    lab::rec(0x0041D0F0, self, name);
    fillObj(out, 0x80);
    return lab::ret32();
}
// 0x005B3060 (__thiscall, no stack args): the string's data pointer
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(self);
    return lab::ret32();
}
// 0x005B28D0 (ZString destructor, __thiscall, no stack args)
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041DB10, 182, ZEngineDataBase_GetTextureData) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0041DB10;
    lab::CallMocks cm;
    cm.mock(0x0041D0F0, (void*)&M41D0F0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x00422CF0, (void*)&lab::MockF32<0x00422CF0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0041DB35, 0x0041DB48, 0x0041DB78, 0x0041DB92, 0x0041DBA8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtFile;
    vtFile.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t file[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C60, file, sizeof file);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, file, sizeof file);
        lab::putp(file, 0, vtFile.slot);
        const uint32_t p1 = c.rng.u32(), p2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p1, p2); }, [&] { return h2::impl::ZEngineDataBase_GetTextureData(self, nullptr, p1, p2); });
    }
}
