// Differential test: ZWINDOW_vf048 (0x004C40C0) against the original code. Lab v2: the direct call 0x0043D200 (__thiscall, RET 4, one stack arg) is mocked; every virtual call is a vtable mock.
// All objects share one vtable:  170 (+0x2A8) -> the manager    177 (+0x2C4) -> zero about half of the time    181 (+0x2D4) -> the scripted focus object (null / this / a chain)
//   9 (+0x24) -> the parent, read from dword[obj+0x10]    180 (+0x2D0, 1 arg)    182 (+0x2D8, 2 args)
// For the flag != 0 path a chain of objects c0 -> c1 -> ... ends in `this` or in null (or the focus object is `this` itself / null), so the parent walk is driven through all its exits.
// EAX is compared in full. The original calls the manager's vf180 / vf181 / vf182 with EAX = the manager pointer (the vf170 result stays in EAX through `mov edx,[eax]` / `mov ecx,eax`),
// and a real manager method can return without writing EAX completely (0x004070F0 is `xor al,al ; ret`). Those three manager slots are therefore naked pass-throughs that see the entry EAX:
// vf180 / vf182 (whose result is the function's result) either return it unchanged (no write), write only AL, or write a full scripted EAX; vf181 (whose result is `head`, a pointer that is
// walked) either returns it unchanged -- head = the manager itself, which is given a parent link for the walk -- or returns the scripted head. So the full-EAX compare and the call logs also
// check that the reimplementation enters these calls with EAX = the manager (preload thunks).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINDOW_vf048.cpp"

namespace {
uint8_t* g_mgr = nullptr;       // the manager (never null: the original dereferences it)
uint8_t* g_head = nullptr;      // what the manager's vf181 returns
void* __fastcall vf048_Slot170(void* self, void*) { lab::rec(170, self); return g_mgr; }
uint32_t __cdecl H181(void* self, uint32_t eaxIn) {
    lab::rec(181, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // returns without writing EAX: head = the manager (a valid object with a parent link)
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_head));       // the scripted focus object
}
__declspec(naked) void M181() {              // __thiscall, no stack arguments (plain RET): calls H181(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H181
        add  esp, 8
        ret
    }
}
uint32_t passEax(uint32_t eaxIn) {           // what a real manager method may do with EAX: nothing / AL only / everything
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
    return lab::ret32();
}
uint32_t __cdecl H180(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(180, self, a[0]);
    return passEax(eaxIn);
}
__declspec(naked) void M180() {              // __thiscall, one stack argument (RET 4)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H180
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H182(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(182, self, a[0], a[1]);
    return passEax(eaxIn);
}
__declspec(naked) void M182() {              // __thiscall, two stack arguments (RET 8)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H182
        add  esp, 12
        ret  8
    }
}
void* __fastcall vf048_Slot9(void* self, void*) { lab::rec(9, self); return h2::rdp(self, 0x10); }
}

LAB_TEST(0x004C40C0, 134, ZWINDOW_vf048) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);          // RET 4; EAX as described in the header of the reimplementation
    const Fn original = (Fn)0x004C40C0;
    lab::MockVT vt;
    vt.set(170, (void*)&vf048_Slot170);
    vt.set(177, (void*)&lab::MockZ<177>::fn);
    vt.set(181, (void*)&M181);
    vt.set(9, (void*)&vf048_Slot9);
    vt.set(180, (void*)&M180);
    vt.set(182, (void*)&M182);
    lab::CallMocks cm;
    cm.mock(0x0043D200, (void*)&lab::MockU32<0x0043D200, uint32_t>::fn);
    cm.sites({0x004C40CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], mgr[0x40], ch[4][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    for (auto& o : ch) sc.add(o, sizeof o);
    g_mgr = mgr;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        for (auto& o : ch) lab::fill(c.rng, o, sizeof o);
        lab::putp(self, 0, vt.slot);
        lab::putp(mgr, 0, vt.slot);
        for (auto& o : ch) lab::putp(o, 0, vt.slot);
        const uint32_t r = c.rng.u32();
        // the manager as `head` (vf181 returning its entry EAX): its parent link ends the walk at once, reaches `this`, or continues into the chain
        switch ((r >> 16) & 3) {
            case 0: lab::putp(mgr, 0x10, nullptr); break;
            case 1: lab::putp(mgr, 0x10, self); break;
            default: lab::putp(mgr, 0x10, ch[0]); break;
        }
        // chain: ch[0] -> ch[1] -> ... -> ch[len-1] -> (this | null)
        const unsigned len = 1 + ((r >> 4) & 3);
        for (unsigned k = 0; k < len; ++k) lab::putp(ch[k], 0x10, k + 1 < len ? (const void*)ch[k + 1] : ((r >> 6) & 1) ? (const void*)self : nullptr);
        switch ((r >> 8) % 4) {
            case 0: g_head = nullptr; break;                     // no focus object
            case 1: g_head = self; break;                        // the focus object is this window itself (first compare succeeds)
            default: g_head = ch[0]; break;                      // a chain that reaches `this` or null
        }
        uint32_t flag = c.rng.u32();
        switch ((r >> 12) & 7) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0x100; break;                         // low byte clear: only `test bl, bl` is looked at
            case 3: flag = 0xFFFFFF00u; break;
            case 4: flag = 0x80; break;
            case 5: flag = 0xFFu; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); },
                  [&] { return h2::impl::ZWINDOW_vf048(self, nullptr, flag); });
    }
}
