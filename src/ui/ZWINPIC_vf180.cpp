// ZWINPIC vtable slot 180 -- 0x004C48F0 -- reset the picture's state and copy five style settings (looked up by name in the config object) into the target object tgt.
//
//   uint32_t __thiscall ZWINPIC_vf180(ZWINPIC* this, ZWINOBJ* tgt, uint32_t unused);    // RET 8; EAX = the EAX of the LAST virtual call (tgt->slot132, 0x210), see below
//
//   this->slot33();                                          // 0x84, no argument, result only feeds EAX
//   this->0x6E->0x2C = 0;  byte this->0x84 = 0;  byte this->0x85 = 0;                 // [this+0x6E] is an unaligned pointer
//   obj = 0x00422270(sys->0x98);                              // `lea eax,[ecx+0x1C4B]`: a sub-object of the engine object (real code, not mocked)
//   for each (name, targetSlot) in { 0x68897C:0x200, 0x688970:0x204, 0x68AF74:0x20C }:           // blocks 1-3, `obj->slot41(name, 0)` (0xA4)
//       if (obj->slot41(name, 0) & 0xFF) {
//           r = obj->slot37(&out, name);                      // 0x94, r -> { object c, value v }
//           tmp = 0; r.c->slot33(r.v, &tmp);                  // 0x84, the second argument is the address of a stack slot (arg0's own slot in the original, zeroed first)
//           tgt->slot[targetSlot](tmp);
//       }
//   if (obj->slot41(0x68AF64, 0) & 0xFF) {                    // block 4: an RGB triple packed as ((a << 8) + b) << 8) + c
//       r = obj->slot37(&out, 0x68AF64);  p = r.c->slot39(r.v, 4);  tgt->slot130(0x208)(((p[0] << 8) + p[1]) << 8) + p[2]);
//   }
//   if (obj->slot41(0x68AF58, 0) & 0xFF) { r = obj->slot37(&out, 0x68AF58); tmp = 0; r.c->slot33(r.v, &tmp); return tgt->slot132(tmp); }
//   else return tgt->slot132(0x4286CCCD);                    // (float 67.4)
//
// EAX AT THE RET AND BETWEEN CALLS (CALLEE-EAX): EVERY call result here is only ever tested through AL, but EAX flows from call to call (nothing between them writes EAX, or the
// original loads it explicitly): the function's EAX is the last call's. All virtual calls go through the helpers V0/V1/V2 below that preload ECX, EAX (the tracked value E) and
// EDX like the original, and E is the full result of the previous call: `mov eax,[esi]` (the vtable) before the first slot-41 call and before every slot-37 call except in block 1
// (where E is `lea eax,[out buffer]`), the loaded value before slot 33 / the target calls. 0x00422270 writes the full EAX (`lea eax,[ecx+0x1c4b]`).
// R2: the original passes the address of two stack areas to game code: the 8 bytes `sub esp,8` reserves (the slot-37 out buffer) and arg0's own stack slot (the slot-33 out value, zeroed
// first); both are modelled by 8-byte locals here (arg1's slot is the neighbour).
// ARITY (call sites): slot 33 (this and r.c) 0 / 2 arguments, 37: 2, 41: 2, 39: 2, target slots 128-132: 1 argument each (RET 4 / RET 8 as pushed).
// Globals: 0x006A8C64 (g_pSysInterface), read once.
// Verified in the function lab (tests/lab/ZWINPIC_vf180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; call fn   (callee RET 0)
__declspec(naked) uint32_t __stdcall ZWINPIC_vf180_V0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
// ... push a ; call fn   (callee RET 4)
__declspec(naked) uint32_t __stdcall ZWINPIC_vf180_V1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ... push b ; push a ; call fn   (callee RET 8; a is the first argument)
__declspec(naked) uint32_t __stdcall ZWINPIC_vf180_V2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a, uint32_t b) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Slot(uint32_t vt, uint32_t off) { return h2::rd<uint32_t>(PP(vt), off); }
} // namespace

uint32_t __fastcall ZWINPIC_vf180(void* self, void* /*edx*/, void* tgt, uint32_t arg1) {
    static const uint32_t kStr[5] = {0x0068897Cu, 0x00688970u, 0x0068AF74u, 0x0068AF64u, 0x0068AF58u};
    static const uint32_t kTgtSlot[5] = {0x200u, 0x204u, 0x20Cu, 0x208u, 0x210u};
    volatile uint32_t outbuf[2] = {0u, 0u};          // the 8 bytes of locals the original reserves (slot-37 out buffer)
    volatile uint32_t slotbuf[2] = {0u, arg1};       // arg0's stack slot (+ its neighbour arg1): the slot-33 out value
    const uint32_t vt0 = h2::rd<uint32_t>(self, 0);
    uint32_t E = ZWINPIC_vf180_V0(Slot(vt0, 0x84), P(self), vt0, vt0);
    h2::wr<uint32_t>(h2::rdp(self, 0x6E), 0x2C, 0u);
    h2::wr<uint8_t>(self, 0x84, 0u);
    h2::wr<uint8_t>(self, 0x85, 0u);
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    E = h2::callThis<uint32_t>(0x00422270, eng);
    const uint32_t obj = E;
    for (int b = 0; b < 5; ++b) {
        const uint32_t str = kStr[b];
        const uint32_t ovt = h2::rd<uint32_t>(PP(obj), 0);
        if (b == 0) E = ovt;
        E = ZWINPIC_vf180_V2(Slot(ovt, 0xA4), obj, E, ovt, str, 0u);
        if ((E & 0xFFu) == 0u) {
            if (b == 4) {
                const uint32_t tvt = h2::rd<uint32_t>(tgt, 0);
                return ZWINPIC_vf180_V1(Slot(tvt, 0x210), P(tgt), E, tvt, 0x4286CCCDu);
            }
            continue;
        }
        const uint32_t ovt2 = h2::rd<uint32_t>(PP(obj), 0);
        E = (b != 0) ? ovt2 : P((const void*)outbuf);        // block 1: `lea eax,[esp+0x10]` (the out buffer's address); blocks 2-5: `mov eax,[esi]`
        E = ZWINPIC_vf180_V2(Slot(ovt2, 0x94), obj, E, ovt2, P((const void*)outbuf), str);
        const uint32_t res = E;
        const uint32_t co = h2::rd<uint32_t>(PP(res), 0);
        const uint32_t v = h2::rd<uint32_t>(PP(res), 4);
        E = v;
        if (b == 3) {
            const uint32_t cvt = h2::rd<uint32_t>(PP(co), 0);
            E = ZWINPIC_vf180_V2(Slot(cvt, 0x9C), co, E, cvt, v, 4u);
            const uint32_t pr = E;
            const uint32_t a = h2::rd<uint32_t>(PP(pr), 0);
            const uint32_t bb = h2::rd<uint32_t>(PP(pr), 4);
            const uint32_t tvt = h2::rd<uint32_t>(tgt, 0);
            const uint32_t cc = h2::rd<uint32_t>(PP(pr), 8);
            const uint32_t packed = (((a << 8) + bb) << 8) + cc;
            E = ZWINPIC_vf180_V1(Slot(tvt, kTgtSlot[b]), P(tgt), E, tvt, packed);
        } else {
            slotbuf[0] = 0u;
            const uint32_t cvt = h2::rd<uint32_t>(PP(co), 0);
            E = ZWINPIC_vf180_V2(Slot(cvt, 0x84), co, E, cvt, v, P((const void*)slotbuf));
            E = slotbuf[0];
            const uint32_t tvt = h2::rd<uint32_t>(tgt, 0);
            E = ZWINPIC_vf180_V1(Slot(tvt, kTgtSlot[b]), P(tgt), E, tvt, slotbuf[0]);
            if (b == 4) return E;
        }
    }
    return E;
}

} // namespace h2::impl
