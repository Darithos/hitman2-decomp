// Differential test: ZLIGHT_vf110 (0x00442B80) against the original code. EAX is compared in full. Lab v2: all direct calls are mocked (callmock.h), the virtual slots go through MockVT tables:
//   0x0047E340   __stdcall(stream), a bare `ret 4` in the exe: logs its argument
//   0x005BF8E0   __thiscall(), type byte: a FULL random EAX whose AL is 1 / 3 / something else (only AL is tested by the original)
//   this slot 9  returns the object `o` (pointer used by the original as the receiver of slot 113); o slot 113 (args &zs, 1; RET 8): writes the WHOLE 0x80-byte ZString local with scripted dwords (R2)
//                and returns either &zs or a pad block pointer (the original passes the result to 0x005B3060 as ECX)
//   0x005B3060 / 0x005B28D0   logs ECX (a stack pointer is logged RELATIVE to the first stack pointer of the run, plus a hash of the local's bytes)
//   0x005C0150 / 0x005C0460   __thiscall(stream, dest, count = 1), RET 8: log the dest pointer relative to the first stack pointer seen (zs when it came first), write one scripted dword into dest
//                (zero a third of the time: the last one, P10, decides bit 2 of this->0x18), return a random EAX (ignored); the relative offsets prove the layout of the original's 0xA8-byte locals
//   0x005BF900   __thiscall(), result overwritten: logged mock
//   0x00404C80   a bare `ret` in the exe: NAKED pass-through mock that returns the entry EAX unchanged, or writes only AL, or a full EAX; the original's EAX at the call is the new this->0x18, so a
//                reimplementation that does not preload EAX like the original returns different bits
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIGHT_vf110.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t s_base = 0;
uint32_t relOf(const void* p) {
    const uint32_t a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    if (s_base == 0) s_base = a;
    return a - s_base;
}
uint32_t hashZs(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x80; i += 4) h = (h ^ lab::get32(p, i)) * 16777619u;
    return h;
}
void* g_obj = nullptr;
void* g_pad = nullptr;

uint32_t __stdcall M47E340(uint32_t a) {
    lab::rec(0x0047E340, nullptr, a);
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* st, void*) {
    lab::rec(0x005BF8E0, st);
    const uint32_t r = lab::ret32();
    uint32_t al;
    switch (lab::ret32() % 3) {
        case 0: al = 1; break;
        case 1: al = 3; break;
        default: al = lab::ret32() & 0xFFu; break;
    }
    return (r & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M9(void* self, void*) {
    lab::rec(9, self);
    return lab::u32Of(g_obj);
}
uint32_t __fastcall M113(void* self, void*, void* zs, uint32_t one) {
    lab::rec(113, self, relOf(zs), one);
    for (size_t k = 0; k < 0x80; k += 4) lab::put32(zs, k, lab::ret32());
    return (lab::ret32() & 1) ? lab::u32Of(zs) : lab::u32Of(g_pad);
}
uint32_t __fastcall M5B3060(void* ecx, void*) {
    lab::rec(0x005B3060, nullptr);
    if (onStack(ecx)) { lab::g_env.log.push_back(relOf(ecx)); lab::g_env.log.push_back(hashZs(ecx)); }
    else lab::g_env.log.push_back(lab::u32Of(ecx));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* ecx, void*) {
    lab::rec(0x005B28D0, nullptr);
    lab::g_env.log.push_back(relOf(ecx));
    lab::g_env.log.push_back(hashZs(ecx));
    return lab::ret32();
}
template <unsigned ADDR> uint32_t __fastcall MRead(void* st, void*, void* dest, uint32_t count) {
    lab::rec(ADDR, st, relOf(dest), count);
    const uint32_t v = (lab::ret32() % 3 == 0) ? 0u : lab::ret32();
    lab::put32(dest, 0, v);
    return lab::ret32();
}
uint32_t __cdecl H404C80(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00404C80, ecxv);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // bare RET: EAX unchanged
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M404C80() {          // __thiscall, no stack args, plain RET: calls H404C80(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H404C80
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00442B80, 351, ZLIGHT_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442B80;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x005C0150, (void*)&MRead<0x005C0150>);
    cm.mock(0x005C0460, (void*)&MRead<0x005C0460>);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.sites({0x00442BA7, 0x00442BAE, 0x00442BE0, 0x00442BF4, 0x00442C02, 0x00442C10, 0x00442C17, 0x00442C29, 0x00442C37, 0x00442C45, 0x00442C53, 0x00442C61,
              0x00442C6F, 0x00442C7D, 0x00442C8B, 0x00442C99, 0x00442CA0, 0x00442CC1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t self[0x40], blk8[0x20], obj[0x40], pad[0x80], stream[0x20];
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(9, (void*)&M9);
    vtObj.set(113, (void*)&M113);
    g_obj = obj; g_pad = pad;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk8, sizeof blk8);
    sc.add(obj, sizeof obj);
    sc.add(pad, sizeof pad);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk8, sizeof blk8);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, pad, sizeof pad);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 8, blk8);
        lab::putp(obj, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { s_base = 0; return original(self, stream); }, [&] { s_base = 0; return h2::impl::ZLIGHT_vf110(self, nullptr, stream); });
    }
}
