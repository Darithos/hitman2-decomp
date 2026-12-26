// ZHITMAN2 vtable slot 338 -- 0x0051EEB0 -- "Die": if ZPlayer_vf338 (0x0045C2D0, CanDie) allows it, flag the hero dead, send HITMAN_DEAD / MSG_ENABLECONTINUE / DisableCUI messages, set the
// 0.5 slow motion, disable the hero controls.
//
//   uint32_t __thiscall ZHITMAN2_vf338(ZHITMAN2* this, uint32_t flag);       // RET 4; EAX = (CanDie EAX with AL = 0) on refusal, else (R & 0xFFFFFF00) | 1, see below
//
// Names: eng() = [[g_pSysInterface 0x006A8C64] + 0x98] (re-read at every use, as the original does); com() = 0x00422270(eng()) = the scene "CCom" (`lea eax,[ecx+0x1C4B]`, no memory access);
// RegMsg(name, line) = 0x004206E0(eng(), name, 0, 0x0068F2CC, line)  (__thiscall RET 16, returns the message id in EAX: its FULL EAX is passed on); vf71 = this->vf71 through the vtable
// pointer read BEFORE the RegMsg call (`mov ebp/edi,[esi]`), 3 stack args (handle, msg, 0), RET 12.
//   r = 0x0045C2D0(a1);                                // __stdcall RET 4 with ECX = this and EAX = a1 (the original loaded EAX with the argument): x87 compare, returns AL = 0/1 and the status
//                                                       // word's AH in bits 8..15, bits 16..31 = the entry EAX (= a1). The thunk below preloads EAX = a1.
//   if (AL(r) == 0) return r;                          // `xor al,al` (AL is already 0): EAX = r in full
//   [[g_pSysInput 0x006A8C68] + 0x28] = 0 (byte);  0x0051B8B0(this);  [this+0x440] |= 0x40000;
//   com()->vf34(0x00687584, &tmp);  vf71(tmp, RegMsg("coolioOUT", 0x1EB6), 0);                  // tmp: ONE dword local (the pushed ECX slot), set to 0 before the call, read back after it
//   if ((uint8_t)[this+0x1165]) { 0x00520760(this);  [this+0x1165] = 0; }
//   com()->vf34(0x0068C950, &tmp);  vf71(tmp, RegMsg(0x0068DF38 "MSG_ENABLECONTINUE", 0x1EBE), 0);
//   if ((uint8_t)a1) {                                  // `cmp byte [esp+0x18],bl`: the function's own argument slot
//       [this+0xD87] = 1;  if (this+0xD88 != &a1) [this+0xD88] = [g_pSysInterface+0x38] + 0x200;        // self-assign style check against the ARGUMENT slot (never equal)
//       [this+0xD8C] = 0 (the vtable is read first);  e = this->vf130(0x0068E128);                          // +0x208, EAX at the call = this+0xD88; the result is tested in FULL
//       if (e) this->vf133(e, 1, 0, 0xBF800000, 0x40400000);                                              // +0x214, 5 stack args, RET 0x14
//       [g_pSysInterface+0x193C] = 0x3F000000;                                                            // slow motion 0.5
//   }
//   this->vf340();  this->vf209();                                                                        // +0x550, +0x344 (RET 0)
//   X = [[eng()+0xAD8]];  x = X->vf144(0x006864E0, 0);   /*+0x240, EAX at the call = X's vtable pointer*/
//   if (x) vf74 = x->vf74(RegMsg(0x0068DFA4 "HITMAN_DEAD", 0x1ED6), 0, 0);                                // +0x128 (vtable read first), EAX at the call = the message id; the result is kept as the carried EAX
//   o = this->vf309();  /*+0x4D4, EAX at the call = the carried EAX (vf74 result, or x when x == 0)*/  if (o) o->vf171(0, 0);   // +0x2AC, RET 8
//   this->vf323();  this->vf322();  this->vf243();                                                        // +0x50C +0x508 +0x3CC, RET 0
//   Y = [g_pSysInterface+0x1704];  Y->vf27(0x0068F044 "HitmanControl");   Y = [g_pSysInterface+0x1704] (re-read);  Y->vf27(0x0068F02C "HitmanControl3rdPerson");     // +0x6C, 1 arg
//   this->vf223(0);                                                                                       // +0x37C
//   com()->vf34(0x0068DF10, &a1);  vf71(a1, RegMsg(0x0068DFA4, 0x1EF0), 0);                               // from here the out pointer is the ARGUMENT SLOT (a1 itself, zeroed first)
//   com()->vf34(0x00686370, &a1);  vf71(a1, RegMsg(0x00688930 "DisableCUI", 0x1EF3), 0);
//   com()->vf34(0x0068DD58 "LevelControlCode", &a1);  w = 0x0040D7D0(a1);                                  // __thiscall RET 0, ECX = the value the callee stored
//   if (w) { R = w->vf55();  /*+0xDC, RET 0, EAX at the call = w*/  return (R & 0xFFFFFF00) | 1; }  else return (w & 0xFFFFFF00) | 1 = 1;   // `mov al,1` after the last EAX (R, or w = 0)
//
// EAX AT THE RET: refusal: the full EAX of 0x0045C2D0 (it hands back the entry EAX in bits 16..31; the original calls it with EAX = a1); success: (R & 0xFFFFFF00) | 1 with R = the result of vf55 (a
// callee that can return without writing EAX: slot 55 has leaky targets such as 0x004307A0, 0x00441DD0, ...) or 1 when 0x0040D7D0 returned 0. Every call whose result is USED goes through a naked
// thunk that loads ECX and EAX like the original: CanDie (EAX = a1), vf130 (EAX = this+0xD88; targets 0x00418C50, 0x00422470 ... leak), vf144 (EAX = vtable of X; 0x0043BA90 leaks), vf74 (EAX = message
// id, result tracked into the next call), vf309 (EAX = the tracked value), vf55 (EAX = w). vf34 / vf71 / vf171 / vf27 / the RET 0 slots and 0x0051B8B0 (leaky, but dead here) results are dead.
// R2: `tmp` is a single dword in the original (the stack slot of the pushed ECX; adjacent slots hold the saved registers), vf34 writes one dword through it; the later out slot is the argument
// slot itself (a dword as well). The mock writes one dword.
// NOT reproduced: the original's stack slot reuse (our `a1` plays the argument slot; its address is a stack address as in the original), EDX at the virtual calls. Not checkable by the lab: the real
// callees (all mocked), the slot arities (from the pushes), the self-assign check can never be equal (this+0xD88 is a heap field, the other operand a stack address), vf34 writing exactly 4 bytes.
// Verified in the function lab (tests/lab/ZHITMAN2_vf338.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = ecxv, EAX = eaxIn, stack args pushed (a0 = first C argument): the callee may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf338_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf338_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf338_Call2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf338_Call3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* fromBits(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
// the method at byte offset `off` of the vtable at `vt`
uintptr_t fnAt(uint32_t vt, unsigned off) { return h2::rd<uint32_t>(fromBits(vt), off); }
// `mov ecx,[g_pSysInterface]; mov ecx,[ecx+0x98]` : the engine object, re-read at every use
void* eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
// 0x00422270(eng())
void* com() { return h2::callThis<void*>(0x00422270, eng()); }
// 0x004206E0(eng, name, 0, file, line)
uint32_t regMsg(void* e, uint32_t name, uint32_t line) { return h2::callThis<uint32_t>(0x004206E0, e, h2::gaddr(name), 0u, h2::gaddr(0x0068F2CC), line); }
// vf71(handle, msg, 0) through the saved vtable pointer
void vf71(void* self, uint32_t vt, uint32_t handle, uint32_t msg) {
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(fnAt(vt, 0x11C))(self, handle, msg, 0u);
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf338(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t selfBits = ptrBits(self);
    uint32_t tmp = 0;                                      // the stack slot of the pushed ECX
    const uint32_t r = ZHITMAN2_vf338_Call1(h2::resolveCall(0x0045C2D0), selfBits, a1, a1);
    if ((r & 0xFFu) == 0u) return r;
    h2::wr<uint8_t>(h2::gp(0x006A8C68), 0x28, 0);
    h2::callThis<uint32_t>(0x0051B8B0, self);
    h2::wr<uint32_t>(self, 0x440, h2::rd<uint32_t>(self, 0x440) | 0x40000u);

    {   // coolioOUT
        void* const c = com();
        tmp = 0;
        h2::vcall<uint32_t>(c, 34, ptrBits(h2::gaddr(0x00687584)), ptrBits(&tmp));
        void* const e = eng();
        const uint32_t handle = *reinterpret_cast<volatile uint32_t*>(&tmp);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t msg = regMsg(e, 0x0068C448, 0x1EB6u);
        vf71(self, vt, handle, msg);
    }
    if (h2::rd<uint8_t>(self, 0x1165) != 0) {
        h2::callThis<uint32_t>(0x00520760, self);
        h2::wr<uint8_t>(self, 0x1165, 0);
    }
    {   // MSG_ENABLECONTINUE
        void* const c = com();
        tmp = 0;
        h2::vcall<uint32_t>(c, 34, ptrBits(h2::gaddr(0x0068C950)), ptrBits(&tmp));
        void* const e = eng();
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t msg = regMsg(e, 0x0068DF38, 0x1EBEu);
        vf71(self, vt, *reinterpret_cast<volatile uint32_t*>(&tmp), msg);
    }
    if ((*reinterpret_cast<volatile uint8_t*>(&a1)) != 0) {
        uint8_t* const fld = static_cast<uint8_t*>(self) + 0xD88;
        h2::wr<uint8_t>(self, 0xD87, 1);
        if (ptrBits(fld) != ptrBits(&a1)) h2::wr<uint32_t>(self, 0xD88, h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38) + 0x200u);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        h2::wr<uint32_t>(self, 0xD8C, 0u);
        const uint32_t e130 = ZHITMAN2_vf338_Call1(fnAt(vt, 0x208), selfBits, ptrBits(fld), ptrBits(h2::gaddr(0x0068E128)));
        if (e130 != 0u) h2::vcall<uint32_t>(self, 133, e130, 1u, 0u, 0xBF800000u, 0x40400000u);
        h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x193C, 0x3F000000u);
    }
    h2::vcall<uint32_t>(self, 340);
    h2::vcall<uint32_t>(self, 209);
    uint32_t carried;
    {
        void* const X = h2::rdp(eng(), 0xAD8);
        const uint32_t vtX = h2::rd<uint32_t>(X, 0);
        const uint32_t x = ZHITMAN2_vf338_Call2(fnAt(vtX, 0x240), ptrBits(X), vtX, ptrBits(h2::gaddr(0x006864E0)), 0u);
        carried = x;
        if (x != 0u) {
            void* const e = eng();
            const uint32_t vtx = h2::rd<uint32_t>(fromBits(x), 0);
            const uint32_t msg = regMsg(e, 0x0068DFA4, 0x1ED6u);
            carried = ZHITMAN2_vf338_Call3(fnAt(vtx, 0x128), x, msg, msg, 0u, 0u);
        }
    }
    {
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t o = ZHITMAN2_vf338_Call0(fnAt(vt, 0x4D4), selfBits, carried);
        if (o != 0u) h2::vcall<uint32_t>(fromBits(o), 171, 0u, 0u);
    }
    h2::vcall<uint32_t>(self, 323);
    h2::vcall<uint32_t>(self, 322);
    h2::vcall<uint32_t>(self, 243);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 27, ptrBits(h2::gaddr(0x0068F044)));
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 27, ptrBits(h2::gaddr(0x0068F02C)));
    h2::vcall<uint32_t>(self, 223, 0u);
    {   // HITMAN_DEAD (out slot = the argument slot)
        void* const c = com();
        *reinterpret_cast<volatile uint32_t*>(&a1) = 0;
        h2::vcall<uint32_t>(c, 34, ptrBits(h2::gaddr(0x0068DF10)), ptrBits(&a1));
        void* const e = eng();
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t msg = regMsg(e, 0x0068DFA4, 0x1EF0u);
        vf71(self, vt, *reinterpret_cast<volatile uint32_t*>(&a1), msg);
    }
    {   // DisableCUI
        void* const c = com();
        *reinterpret_cast<volatile uint32_t*>(&a1) = 0;
        h2::vcall<uint32_t>(c, 34, ptrBits(h2::gaddr(0x00686370)), ptrBits(&a1));
        void* const e = eng();
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t msg = regMsg(e, 0x00688930, 0x1EF3u);
        vf71(self, vt, *reinterpret_cast<volatile uint32_t*>(&a1), msg);
    }
    void* const c = com();
    *reinterpret_cast<volatile uint32_t*>(&a1) = 0;
    h2::vcall<uint32_t>(c, 34, ptrBits(h2::gaddr(0x0068DD58)), ptrBits(&a1));
    const uint32_t w = h2::callThis<uint32_t>(0x0040D7D0, fromBits(*reinterpret_cast<volatile uint32_t*>(&a1)));
    if (w != 0u) {
        const uint32_t R = ZHITMAN2_vf338_Call0(fnAt(h2::rd<uint32_t>(fromBits(w), 0), 0xDC), w, w);
        return (R & 0xFFFFFF00u) | 1u;
    }
    return (w & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
