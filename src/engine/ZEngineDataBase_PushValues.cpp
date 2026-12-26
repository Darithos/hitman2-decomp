// ZEngineDataBase::PushValues -- 0x004231A0 -- hand the per-scene state of the engine database over to a NewScene object a1 (counters, pointer fields, the 0x20-dword
// table at this+0x44, the 0x402-dword table at this+0xC37, three dwords of the system interface) and reset the engine's copies.
//
//   uint32_t __thiscall ZEngineDataBase_PushValues(ZEngineDataBase* this, NewScene* a1);        // RET 4
//
//   if (this[0x5D0F] == 0) { s = [0x006A8C64]; if (byte s[0x1894]) s.vf17(); }                    // +0x44, no args
//   this[0x14] = 0;  m = 0x004DFA10(0x1C);  r = m ? 0x005ADE50(m, 0x80, 0) : 0;                   // cdecl alloc; thiscall RET 8 (writes EAX = this)
//   x = this[0xBB3]; this[8] = r; this[0xC] = 0; a1[0x1150] = x; this[0xBB3] = 0; this[0x5D0F] += 1;
//   o = [0x006A8C64][0x18A0]; if (o) o.vf5(0x006A537C);                                           // +0x14, 1 arg (the ADDRESS of a global, not dereferenced here)
//   if (this[0xAD8] == 0) return EAX;  (*)
//   a1[0x80] = 0; a1[0x1138] = s[0x1704]; s[0x1704] = 0; a1[0x1144] = this[0x1C47]; this[0x1C47] = 0; a1[0x1148] = this[0x40]; this[0x40] = 0;
//   a1[0x114C] = this[4]; this[4] = 0; a1[0x1154] = this[0xAE8]; this[0xAE8] = 0; a1[0x110] = 0; a1[0x84] = this[0xAD8];
//   copy 0x20 dwords this+0x44 -> a1+0x8C (rep movsd);
//   a1[0x110] = s[0x170C].vf29();  s[0x170C].vf30(0);  m = 0x004DFA10(0x2C);  r = m ? 0x005AF5A0(m, 8, 0) : 0;  s[0x170C].vf30(r);      // +0x74 / +0x78
//   this[0xAD8] = 0; zero 0x20 dwords at this+0x44; copy 0x402 dwords this+0xC37 -> a1+0x11C; a1[0x1124] = this[0x1C3F];
//   for (k, d) in {(0x38, 0x112C), (0x3C, 0x1130), (0x28, 0x1134)}: if (a1 + d != s + k) a1[d] = s[k];                  // the original's self-assignment guard
//   a1[0x1158] = this[0xC4]; this[0xC4] = 0; s.vf59();                                              // +0xEC, no args
//   zero 0x402 dwords at this+0xC37; this[0x1C43] = 0; this[0x1C3F] = 0;
//   return 0x00420B20(this);                                                                        // ClearScene...: thiscall, no args (*)
//   (s = [0x006A8C64] is RE-READ at every use, as the original does; offsets are byte offsets, most are unaligned dwords.)
//
// (*) EAX: path this[0xAD8] == 0: the EAX of the last write before the ret = o.vf5's result when o != 0 (receiver loaded from memory: any class; the original has EAX = o's vtable
//     pointer at the call -> naked thunk VcEax1 preloads it), else the result of 0x005ADE50 (= m, always written) or 0 for a null allocation.
//     Full path: the result of 0x00420B20, which writes EAX itself on every path (its first instruction in the loop is `mov eax,[esi]`), so its result does not depend on the
//     entry EAX (= 0 in the original). a1[0x110] = s[0x170C].vf29(): EAX at the call = the system interface pointer -> naked thunk VcEax0 preloads it (receiver: any class).
// UNCHECKED by the lab: the real classes behind the virtual slots; the pop counts 0 (vf17, vf29, vf59) and 4 (vf5, vf30) are inferred from the pushes before each call and from the
//     ESP-relative frame accesses after them (the original reads its argument a1 at [esp+0x20] after the vf17 call). The SEH frame / state variable is not reproduced.
// Global read: 0x006A8C64 (pointer, 11 reads). Verified in the function lab (tests/lab/ZEngineDataBase_PushValues.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint8_t* B(void* p, uint32_t off) { return static_cast<uint8_t*>(p) + off; }

// ecx = obj ; edx = [[obj] + byteOff] ; eax = eaxIn ; call edx ; ret 12          (a virtual method without stack arguments, EAX preloaded)
__declspec(naked) uint32_t __stdcall PushValues_VcEax0(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// the same with ONE stack argument ; ret 16
__declspec(naked) uint32_t __stdcall PushValues_VcEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline void CopyDwords(void* dst, const void* src, uint32_t n) {     // rep movsd: forward, one dword at a time
    for (uint32_t i = 0; i < n; ++i) h2::wr<uint32_t>(dst, 4 * i, h2::rd<uint32_t>(src, 4 * i));
}
inline void ZeroDwords(void* dst, uint32_t n) {                      // rep stosd with eax = 0
    for (uint32_t i = 0; i < n; ++i) h2::wr<uint32_t>(dst, 4 * i, 0u);
}
} // namespace

uint32_t __fastcall ZEngineDataBase_PushValues(void* self, void* /*edx*/, void* a1) {
    if (h2::rd<uint32_t>(self, 0x5D0F) == 0) {
        void* const s = h2::gp(0x006A8C64);
        if (h2::rd<uint8_t>(s, 0x1894) != 0) h2::vcall<uint32_t>(s, 17);
    }
    h2::wr<uint32_t>(self, 0x14, 0u);
    const uint32_t m = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    uint32_t eax = 0;
    if (m != 0) eax = h2::callThis<uint32_t>(0x005ADE50, P(m), 0x80u, 0u);
    const uint32_t x = h2::rd<uint32_t>(self, 0xBB3);
    h2::wr<uint32_t>(self, 8, eax);
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(a1, 0x1150, x);
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x5D0F) + 1u;
    h2::wr<uint32_t>(self, 0xBB3, 0u);
    h2::wr<uint32_t>(self, 0x5D0F, cnt);
    {
        void* const o = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
        if (o != nullptr) eax = PushValues_VcEax1(o, 0x14, h2::rd<uint32_t>(o, 0), A(h2::gaddr(0x006A537C)));
    }
    if (h2::rd<uint32_t>(self, 0xAD8) == 0) return eax;

    h2::wr<uint32_t>(a1, 0x80, 0u);
    h2::wr<uint32_t>(a1, 0x1138, h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x1704));
    h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x1704, 0u);
    h2::wr<uint32_t>(a1, 0x1144, h2::rd<uint32_t>(self, 0x1C47));
    const uint32_t v40 = h2::rd<uint32_t>(self, 0x40);
    h2::wr<uint32_t>(self, 0x1C47, 0u);
    h2::wr<uint32_t>(a1, 0x1148, v40);
    const uint32_t v4 = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0x40, 0u);
    h2::wr<uint32_t>(a1, 0x114C, v4);
    const uint32_t vAE8 = h2::rd<uint32_t>(self, 0xAE8);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(a1, 0x1154, vAE8);
    const uint32_t vAD8 = h2::rd<uint32_t>(self, 0xAD8);
    h2::wr<uint32_t>(self, 0xAE8, 0u);
    h2::wr<uint32_t>(a1, 0x110, 0u);
    h2::wr<uint32_t>(a1, 0x84, vAD8);
    CopyDwords(B(a1, 0x8C), B(self, 0x44), 0x20);
    {
        void* const s = h2::gp(0x006A8C64);
        h2::wr<uint32_t>(a1, 0x110, PushValues_VcEax0(h2::rdp(s, 0x170C), 0x74, A(s)));
    }
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 30, 0u);
    const uint32_t m2 = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
    uint32_t r2 = 0;
    if (m2 != 0) r2 = h2::callThis<uint32_t>(0x005AF5A0, P(m2), 8u, 0u);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 30, r2);
    h2::wr<uint32_t>(self, 0xAD8, 0u);
    ZeroDwords(B(self, 0x44), 0x20);
    CopyDwords(B(a1, 0x11C), B(self, 0xC37), 0x402);
    h2::wr<uint32_t>(a1, 0x1124, h2::rd<uint32_t>(self, 0x1C3F));
    {
        const uint8_t* src = static_cast<const uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
        uint8_t* dst = B(a1, 0x112C);
        if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
        src = static_cast<const uint8_t*>(h2::gp(0x006A8C64)) + 0x3C;
        dst = B(a1, 0x1130);
        if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
        src = static_cast<const uint8_t*>(h2::gp(0x006A8C64)) + 0x28;
        dst = B(a1, 0x1134);
        if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
    }
    h2::wr<uint32_t>(a1, 0x1158, h2::rd<uint32_t>(self, 0xC4));
    h2::wr<uint32_t>(self, 0xC4, 0u);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 59);
    ZeroDwords(B(self, 0xC37), 0x402);
    h2::wr<uint32_t>(self, 0x1C43, 0u);
    h2::wr<uint32_t>(self, 0x1C3F, 0u);
    return h2::callThis<uint32_t>(0x00420B20, self);
}

} // namespace h2::impl
