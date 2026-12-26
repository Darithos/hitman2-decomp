// ZActor vtable slot 83 -- 0x00464770 -- (re)initialise the actor's engine links: bind the scene com object / engine tables to this actor, fetch a geometry reference by name,
// copy the current-time word from the system interface and copy a name string into the field at +0x43B.
//
//   uint32_t __thiscall ZActor_vf083(ZActor* this);                // plain RET; EAX = the result of the last call (ZString destructor 0x005B28D0), see below
//
//   callThis(0x00480710, this);                                    // ZLNKWHANDS_vf083 (base), RET 0, result dead
//   sys = [0x006A8C64];  eng = [sys+0x98];  com = callThis(0x00422270, eng);                   // GetSceneCom (= eng + 0x1C4B)
//   uint32_t local = 0;  com.vf34(0x006864A8, &local);              // vtable +0x88, __thiscall, 2 stack args (RET 8); local is a DWORD at the bottom of a 0x84-byte frame (the callee may write all 0x84)
//   eng = [[0x006A8C64] + 0x98];  vtThis = [this];  r1 = callThis(0x00424330, eng, local);      // GeomRefToPtr, 1 stack arg (tail jmp 0x00428470, writes EAX on every path)
//   r2 = this.vf352(r1);   (vtThis, +0x580, 1 arg; EAX at the call = r1)
//   r3 = this.vf353();     (vtable re-read, +0x584, no args; EAX at the call = r2);   if (r3 != 0) this.vf354(1);       // (+0x588; EAX = the vtable pointer; result dead)
//   o = [[0x006A8C64] + 0x189C];  if (o) o.vf32(this);              // +0x80, 1 arg, result dead
//   eng = [[0x006A8C64] + 0x98];  c2 = [eng + 0xAD8];  r4 = c2.vf144(0x006864E0, 0);   // +0x240, 2 stack args; EAX at the call = [0x006A8C64] (the system interface pointer)
//   eng = [[0x006A8C64] + 0x98];  ref = callThis(0x00424310, eng, r4);      // GeomPtrToRef: tail jmp 0x004283E0 -> 0x00428370, writes EAX on every path
//   vt = [this];  [this+0x682] = ref;  this.vf375(1);               // the vtable is read BEFORE the store; +0x5DC, 1 arg, result dead
//   byte[0x55B] = 0;  s = [0x006A8C64] + 0x38;  if (this+0x55C != s) [this+0x55C] = [s];            // (a dword copy from the system interface; the guard is a pointer-identity test)
//   n = this.vf9();        (+0x24, no args; EAX at the call = [this] the vtable pointer);  name = [n + 4];  if (name == 0) name = 0x00684A94;     // [n+4] is read unchecked
//   ZString str(name);  (0x005B2980, 1 arg = the const char*; str = bytes 4..0x84 of the 0x84-byte frame);  callThis(0x005B2B60, this+0x43B, &str);  return callThis(0x005B28D0, &str);
//
// EAX AT THE RET: the result of the ZString destructor 0x005B28D0 (it writes EAX first thing: the string's data pointer, or the allocator's free result): in the original that is usually
// an address inside ITS stack frame (inline buffer), in ours the address inside OUR frame -- stack junk that cannot be bit-identical in the game; callers do not use it.
// CALLEE-EAX: every virtual call whose result is tested / used (vf352, vf353, vf9, vf144) is made through a naked thunk that preloads EAX like the original (CallThisEax0/1/2): all of them
// are methods of `this` (ZActor and descendants) or of objects of unknown class, and may return without writing EAX; the lab mocks sometimes return their ENTRY EAX unchanged.
// R2: the frame is 0x84 bytes (the vf34 callee gets the address of its first dword, the ZString constructor the address 4 bytes above it with 0x80 bytes of room).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 6 times, each time afresh; used unchecked); 0x006864A8, 0x006864E0, 0x00684A94 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZActor_vf083.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t G(uintptr_t addr) { return A(h2::gaddr(addr)); }
inline uintptr_t slotFn(uint32_t vt, uint32_t off) { return static_cast<uintptr_t>(rd<uint32_t>(P(vt), off)); }
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method, no stack arguments, may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf083_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with ONE stack argument
__declspec(naked) uint32_t __stdcall ZActor_vf083_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with TWO stack arguments
__declspec(naked) uint32_t __stdcall ZActor_vf083_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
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
} // namespace

uint32_t __fastcall ZActor_vf083(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t thisBits = A(self);
    h2::callThis<uint32_t>(0x00480710, self);

    uint8_t frame[0x84];                                    // the original's `sub esp,0x84`: [0..4) the DWORD out-variable, [4..0x84) the ZString
    uint8_t* const str = frame + 4;

    void* const eng0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t com = h2::callThis<uint32_t>(0x00422270, eng0);
    wr<uint32_t>(frame, 0, 0u);
    const uint32_t vtCom = rd<uint32_t>(P(com), 0);
    // com.vf34(0x006864A8, &local): result dead (EAX is overwritten by the next global load)
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(slotFn(vtCom, 0x88))(P(com), G(0x006864A8), A(frame));

    const uint32_t local = rd<uint32_t>(frame, 0);
    const void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vtThis = rd<uint32_t>(self, 0);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, eng1, local);
    const uint32_t r2 = ZActor_vf083_CallThisEax1(slotFn(vtThis, 0x580), thisBits, r1, r1);
    const uint32_t vt2 = rd<uint32_t>(self, 0);
    const uint32_t r3 = ZActor_vf083_CallThisEax0(slotFn(vt2, 0x584), thisBits, r2);
    if (r3 != 0u) {
        const uint32_t vt3 = rd<uint32_t>(self, 0);
        ZActor_vf083_CallThisEax1(slotFn(vt3, 0x588), thisBits, vt3, 1u);
    }

    void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (o != nullptr) {
        const uint32_t vto = rd<uint32_t>(o, 0);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(slotFn(vto, 0x80))(o, thisBits);
    }

    void* const sys2 = h2::gp(0x006A8C64);
    void* const eng2 = h2::rdp(sys2, 0x98);
    void* const c2 = h2::rdp(eng2, 0xAD8);
    const uint32_t vtc2 = rd<uint32_t>(c2, 0);
    const uint32_t r4 = ZActor_vf083_CallThisEax2(slotFn(vtc2, 0x240), A(c2), A(sys2), G(0x006864E0), 0u);
    const void* const eng3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng3, r4);
    const uint32_t vt4 = rd<uint32_t>(self, 0);
    wr<uint32_t>(self, 0x682, ref);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(slotFn(vt4, 0x5DC))(self, 1u);

    wr<uint8_t>(self, 0x55B, 0);
    const uint32_t s38 = A(h2::gp(0x006A8C64)) + 0x38u;
    if (A(base + 0x55C) != s38) wr<uint32_t>(self, 0x55C, rd<uint32_t>(P(s38), 0));

    const uint32_t vt5 = rd<uint32_t>(self, 0);
    const uint32_t n = ZActor_vf083_CallThisEax0(slotFn(vt5, 0x24), thisBits, vt5);
    uint32_t name = rd<uint32_t>(P(n), 4);
    if (name == 0u) name = G(0x00684A94);
    h2::callThis<uint32_t>(0x005B2980, str, name);
    h2::callThis<uint32_t>(0x005B2B60, base + 0x43B, A(str));
    return h2::callThis<uint32_t>(0x005B28D0, str);
}

} // namespace h2::impl
