// ZEngineDataBase constructor -- 0x0041BD70 -- construct the members, register the sysinterface strings, zero the state and (maybe) allocate the 8-byte sub-object at +0xAE0.
//
//   ZEngineDataBase* __thiscall ZEngineDataBase_ctor(ZEngineDataBase* this, const char* name);        // RET 4; EAX = this (`mov eax,esi` before the single RET), a full 32-bit write
//
// In the original's order (every store is at its place relative to the calls: the mocks of the lab write over the member extents, so a store moved across a call is seen):
//   [+0x10] = 0   [+0x14] = 0                                       (dwords)
//   0x005AEDD0(this+0x18, 8, 0x457)                                   __thiscall RET 8 (pushed 0x457, 8: C order (8, 0x457))
//   0x0041BAC0(this+0xC8)   0x005AE590(this+0xAEC)                    __thiscall RET 0
//   [+0xB9D] = 0 (dword)   [+0xBAE] = 0 (byte)   S = this+0xBB7 (a 0x80-byte string object)
//   0x005B2900(S)                                                     string default ctor, __thiscall RET 0
//   0x005B1260(this+0x1C4B)                                           "CCom" ctor, __thiscall RET 0
//   [+0x5D2B] = 0
//   sys = [0x006A8C64]; vt = [sys]  (vtable read once);  r = sys->vf75(0x006844F0, 0x104)  (vtable +0x12C, 2 stack args, RET 8);  sys2 = [0x006A8C64] (re-read);
//   vt->vf71(sys2; r, 0x006844F0, 0x104)  (the SAVED vtable +0x11C, 3 stack args, RET 12)
//   dword stores 0: +0x5D23 +0xBA1 +0xBA5 +0x5D1F;  +0x5D1B = 0x006A8370 (the address of a global);  +0x5D13 +0x5D17 = 0;  +0x5D27 = 1;  byte stores 0: +0xBAC +0xBAA;  [+0xBB3] = 0 (dword);  [+0xBAD] = 0 (byte)
//   local string L (0x80 bytes, the original's frame): 0x005B2980(L, name) (RET 4)  0x005B2B60(S, L) (RET 4: assign)  0x005B28D0(L) (dtor)
//   byte stores 0: +0xB9C;  [+4] = 0;  bytes +0xB98 +0xB99 +0xB9A +0xB9B = 0;  dwords 0: +0x40 +0x1C47 +0xAE8 +0xAE4 +0xAD8
//   `rep stosd` EAX = 0: ECX = 0x20 at this+0x44 (0x80 bytes), later ECX = 0x402 at this+0xC37 (0x1008 bytes): explicit forward dword loops (DF clear) through volatile pointers
//   [+0xBA9] = 0 (byte) before the second stos; after it: dwords 0: +0x1C43 +0x1C3F +0x5D0F;  [+0xBAB] = 0 (byte);  dwords 0: +8 +0xC +0xC4 +0x5D2F..+0x5D83 (22 dwords, step 4) +0xADC
//   p = 0x004DFA10(8)  (__cdecl allocation);  obj = p ? 0x0042A7E0(p) : 0;  [+0xAE0] = obj                        // the ctor writes EAX = p in full (`mov eax,ecx`)
//   if (0x005B2150(0x005B3060(S), 0x006844E8) == 0 || 0x005B2150(0x005B3060(S), 0x006844E0) == 0) [+0xBAB] = 1   // 0x005B3060: `mov eax,[ecx]` (string data pointer); 0x005B2150 is a
//                                                                                     __fastcall(ECX = char*, EDX = pattern) returning a full EAX; the second call only when the first is non-zero
//   return this;
//
// EAX AT THE RET: `this` on the single path; no callee result reaches it. Callee-EAX: none of the callees (0x005AEDD0, 0x0041BAC0, 0x005AE590, 0x005B2900, 0x005B1260, 0x005B2980, 0x005B2B60, 0x005B28D0,
// 0x004DFA10, 0x0042A7E0, 0x005B3060, 0x005B2150) can return the entry EAX (tools/audit_callee_eax.py: not leaky); the results that are used are the vf75 result (passed on), the 0x0042A7E0 result
// (stored), 0x005B3060 / 0x005B2150 (arguments / tests): plain calls. The two sysinterface slots (71, 75) have 2 targets each, none leaky.
// R2: the original's frame is `sub esp,0x88`: [esp+0x10] = a spare dword, [esp+0x14] = an unwind slot, the string L is the remaining 0x80 bytes (B+0x18 .. B+0x97); the local array has that layout.
// NOT reproduced (not observable unless an exception propagates out of a callee): the MSVC 6 SEH frame (push -1 / push 0x0062B39A / fs:[0] chain, the trylevel stores 0..5, the saved `this` slot).
// Unchecked by the lab: the real member constructors (mocked; their extents are guessed by the mocks), the real string class (0x80 bytes from the decompile).
// Verified in the function lab (tests/lab/ZEngineDataBase_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* off(void* self, uintptr_t o) { return static_cast<uint8_t*>(self) + o; }
// rep stosd with EAX = 0, DF clear: `count` dwords from base+o, one dword at a time, forward
void stosd0(void* self, uintptr_t o, uint32_t count) {
    uint8_t* d = static_cast<uint8_t*>(self) + o;
    for (uint32_t n = count; n != 0; --n) {
        *reinterpret_cast<volatile uint32_t*>(d) = 0u;
        d += 4;
    }
}
// 0x005B2150: __fastcall(ECX = char*, EDX = pattern), RET 0, full EAX
uint32_t strCmpLike(uint32_t ecxv, uint32_t edxv) {
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2150))(ecxv, edxv);
}
} // namespace

void* __fastcall ZEngineDataBase_ctor(void* self, void* /*edx*/, const char* name) {
    alignas(4) uint8_t frame[0x88];                       // the original's `sub esp,0x88`: +0 spare, +4 unwind slot, +8 the 0x80-byte string L
    void* const L = frame + 8;
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::callThis<uint32_t>(0x005AEDD0, off(self, 0x18), 8u, 0x457u);
    h2::callThis<uint32_t>(0x0041BAC0, off(self, 0xC8));
    h2::callThis<uint32_t>(0x005AE590, off(self, 0xAEC));
    void* const S = off(self, 0xBB7);
    h2::wr<uint32_t>(self, 0xB9D, 0u);
    h2::wr<uint8_t>(self, 0xBAE, 0);
    h2::callThis<uint32_t>(0x005B2900, S);
    h2::callThis<uint32_t>(0x005B1260, off(self, 0x1C4B));
    h2::wr<uint32_t>(self, 0x5D2B, 0u);
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t vt = h2::rd<uint32_t>(sys, 0);                                   // edi = [ecx]: the vtable pointer, read once
    void* const vtp = reinterpret_cast<void*>(static_cast<uintptr_t>(vt));
    const uint32_t r75 = reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t)>(h2::rd<uint32_t>(vtp, 0x12C))(sys, ptrBits(h2::gaddr(0x006844F0)), 0x104u);
    void* const sys2 = h2::gp(0x006A8C64);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(h2::rd<uint32_t>(vtp, 0x11C))(sys2, r75, ptrBits(h2::gaddr(0x006844F0)), 0x104u);
    h2::wr<uint32_t>(self, 0x5D23, 0u);
    h2::wr<uint32_t>(self, 0xBA1, 0u);
    h2::wr<uint32_t>(self, 0xBA5, 0u);
    h2::wr<uint32_t>(self, 0x5D1F, 0u);
    h2::wr<uint32_t>(self, 0x5D1B, ptrBits(h2::gaddr(0x006A8370)));
    h2::wr<uint32_t>(self, 0x5D13, 0u);
    h2::wr<uint32_t>(self, 0x5D17, 0u);
    h2::wr<uint32_t>(self, 0x5D27, 1u);
    h2::wr<uint8_t>(self, 0xBAC, 0);
    h2::wr<uint8_t>(self, 0xBAA, 0);
    h2::wr<uint32_t>(self, 0xBB3, 0u);
    h2::wr<uint8_t>(self, 0xBAD, 0);
    h2::callThis<uint32_t>(0x005B2980, L, ptrBits(name));
    h2::callThis<uint32_t>(0x005B2B60, S, L);
    h2::callThis<uint32_t>(0x005B28D0, L);
    h2::wr<uint8_t>(self, 0xB9C, 0);
    h2::wr<uint32_t>(self, 0x4, 0u);
    h2::wr<uint8_t>(self, 0xB98, 0);
    h2::wr<uint8_t>(self, 0xB99, 0);
    h2::wr<uint8_t>(self, 0xB9A, 0);
    h2::wr<uint8_t>(self, 0xB9B, 0);
    h2::wr<uint32_t>(self, 0x40, 0u);
    h2::wr<uint32_t>(self, 0x1C47, 0u);
    h2::wr<uint32_t>(self, 0xAE8, 0u);
    h2::wr<uint32_t>(self, 0xAE4, 0u);
    h2::wr<uint32_t>(self, 0xAD8, 0u);
    stosd0(self, 0x44, 0x20);
    h2::wr<uint8_t>(self, 0xBA9, 0);
    stosd0(self, 0xC37, 0x402);
    h2::wr<uint32_t>(self, 0x1C43, 0u);
    h2::wr<uint32_t>(self, 0x1C3F, 0u);
    h2::wr<uint32_t>(self, 0x5D0F, 0u);
    h2::wr<uint8_t>(self, 0xBAB, 0);
    h2::wr<uint32_t>(self, 0x8, 0u);
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 0xC4, 0u);
    for (uintptr_t o = 0x5D2F; o <= 0x5D83; o += 4) h2::wr<uint32_t>(self, o, 0u);
    h2::wr<uint32_t>(self, 0xADC, 0u);
    void* const p = h2::callCdecl<void*>(0x004DFA10, 8u);
    uint32_t obj = 0u;
    if (p != nullptr) obj = h2::callThis<uint32_t>(0x0042A7E0, p);
    h2::wr<uint32_t>(self, 0xAE0, obj);
    const uint32_t a = h2::callThis<uint32_t>(0x005B3060, S);
    if (strCmpLike(a, ptrBits(h2::gaddr(0x006844E8))) == 0u || strCmpLike(h2::callThis<uint32_t>(0x005B3060, S), ptrBits(h2::gaddr(0x006844E0))) == 0u)
        h2::wr<uint8_t>(self, 0xBAB, 1);
    return self;
}

} // namespace h2::impl
