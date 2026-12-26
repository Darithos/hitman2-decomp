// ZEngineDataBase::SaveGame -- 0x0041C2E0 -- write a saved game a1: three sections (kind 1 = header + path, kind 3 = the world, kind 2 = engine state) are serialised into one
// 10 MB scratch buffer through a stack writer object W and flushed with 0x0042B2B0; the "pause" notification 0x005BF3B0(1)/(0) is sent to every object of the animation list
// before and after.
//
//   uint32_t __thiscall ZEngineDataBase_SaveGame(ZEngineDataBase* this, const char* a1);       // RET 4
//
//   buf = 0x004DFA10(10000000);                                                   // cdecl alloc
//   for (it = [0x006A8C64][0x98][0xAD8][8]; it; ) { 0x005BF3B0(it, 1); [0x006A8C64][0x98][0xAD8].vf21(&it); }   // +0x54; RET 4 thunk to it[0x54].vf4
//   S1 = 0x005B2980((this+0x18).vf13(0) + 6);                                     // string ctor from a char*; vf13 = +0x34
//   [0x006A8C64].vf43(&S2);                                                       // +0xAC: fills the string S2 (the base path)
//   len = strlen(S2.c_str());  off = (0x00619100(S1.c_str(), S2.c_str(), len) == 0) ? len : 0;      // cdecl 3 args (c_str = 0x005B3060, run for real)
//   if (S1.c_str()[off] == '\\' || S1.c_str()[off] == '/') ++off;
//   W.0x0042ABE0(buf, 10000000); W.0x0042AD60(0, 0); 0x0042AD80(W, 0); W.0x0042BDC0(0x40); W.0x0042BF00(S1.c_str() + off);
//   bl = W.0x0042B2B0(a1, 1);  W.0x0042ACD0();                                     // only AL of 0x0042B2B0 is used (it always sets AL); 0x0042ACD0 = ~W (tail thunk)
//   W.0x0042ABE0(buf, 10000000); W.0x0042AD60(5, 0x14);
//   if (o = [0x006A8C64][0x189C]) o.vf35(&W);  0x00425D60(this[4], &W);  if (o = [0x006A8C64][0x18A0]) o.vf15(&W);  if (o = [0x006A8C7C]) o.vf52(&W);   // +0x8C, +0x3C, +0xD0
//   0x0042AD80(W, 0xA);  [0x006A8C64][0x1704].vf34(&W);  0x0041C2B0(&W);  bl |= W.0x0042B2B0(a1, 3);  W.0x0042ACD0();                                   // +0x88
//   W.0x0042ABE0(buf, 10000000); W.0x0042AD60(1, 4); 0x0042AD80(W, 1);
//   W.0x0042BE00(byte this[0xB9C]); W.0x0042BDC0(this[0xB9D]); W.0x0042BDC0(this[0x5D27]); W.0x0042BE00(byte this[0xB98]);
//   [0x006A8C64].vf0(&W);  0x0041CBD0(ECX = this, &W);  0x00420B80(this, &W);  bl |= W.0x0042B2B0(a1, 2);  W.0x0042ACD0();
//   0x004029D0(buf);                                                               // free
//   for (it = [0x006A8C64][0x98][0xAD8][8]; it; ) { 0x005BF3B0(it, 0); ...vf21(&it); }
//   0x005B28D0(&S2);  r = 0x005B28D0(&S1);                                          // string dtors
//   return (r & 0xFFFFFF00) | bl;                                                   // `mov al,bl`: the upper 24 bits are the last dtor's EAX
//
// Callee-EAX: 0x005B28D0 writes EAX in its first instruction (mov eax,[ecx]); 0x0042B2B0 has a single exit through `mov al,bl`. (this+0x18).vf13's result is used as a pointer:
// it is called through a naked thunk with the EAX the original has there (g_pSysInterface when the first list loop did not run, else the result of the last vf21 call, which is
// itself made with EAX = &it like the original).
// Nested call sites: the `push len` before the two c_str calls belongs to 0x00619100 (c_str takes no arguments: `mov eax,[ecx]; ret`).
// FRAME (R2): 0x12C bytes of locals: it at +0, W at +4 (0x28 bytes, up to S1), S1 at +0x2C, S2 at +0xAC (0x80 bytes each): `frame[0x12C]` keeps that layout. The original's dead
// store of ESP into +0x28 (a compiler temporary for the pushed argument of the 0xB9D call) and the SEH state are not reproduced.
// UNCHECKED by the lab: the classes behind the virtual slots (pop counts 4 inferred from one push each: the frame is ESP-relative afterwards); 0x0041CBD0 does not read ECX (it is
// given `this` like the original); 0x0042AD80 / 0x0042ACD0 are tail thunks (pop counts 4 / 0 from their targets' use, not read).
// Globals read: 0x006A8C64 (pointer, re-read at every use), 0x006A8C7C (pointer). Verified in the function lab (tests/lab/ZEngineDataBase_SaveGame.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = obj ; edx = [[obj] + byteOff] ; eax = eaxIn ; push arg ; call edx ; ret 16
__declspec(naked) uint32_t __stdcall SG_Vc1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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
inline void* Adb() { return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8); }
inline const char* CStr(void* s) { return h2::callThis<const char*>(0x005B3060, s); }
// the second list loop: for (it = adb[8]; it; ) { 0x005BF3B0(it, 0); adb.vf21(&it); }   (here the original calls vf21 with EAX = adb's vtable pointer; the result is not used)
inline void ResumeLoop(uint32_t* it) {
    *it = h2::rd<uint32_t>(Adb(), 8);
    while (*it != 0) {
        h2::callThis<uint32_t>(0x005BF3B0, reinterpret_cast<void*>(static_cast<uintptr_t>(*it)), 0u);
        void* const adb = Adb();
        SG_Vc1(adb, 0x54, h2::rd<uint32_t>(adb, 0), A(it));
    }
}
inline void WriterOpen(void* W, uint32_t buf, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x0042ABE0, W, buf, 10000000u);
    h2::callThis<uint32_t>(0x0042AD60, W, a, b);
}
} // namespace

uint32_t __fastcall ZEngineDataBase_SaveGame(void* self, void* /*edx*/, uint32_t a1) {
    uint8_t frame[0x12C];
    uint32_t* const it = reinterpret_cast<uint32_t*>(frame);
    uint8_t* const W = frame + 4;
    uint8_t* const S1 = frame + 0x2C;
    uint8_t* const S2 = frame + 0xAC;

    const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, 10000000u);
    void* const s0 = h2::gp(0x006A8C64);
    uint32_t eax = A(s0);                            // what the original has in EAX when the first loop does not run
    {
        *it = h2::rd<uint32_t>(h2::rdp(h2::rdp(s0, 0x98), 0xAD8), 8);
        while (*it != 0) {
            h2::callThis<uint32_t>(0x005BF3B0, reinterpret_cast<void*>(static_cast<uintptr_t>(*it)), 1u);
            eax = SG_Vc1(Adb(), 0x54, A(it), A(it));      // EAX at this call = &it (lea eax,[esp+0x10])
        }
    }
    {
        void* const o18 = static_cast<uint8_t*>(self) + 0x18;
        const uint32_t p = SG_Vc1(o18, 0x34, eax, 0u);
        h2::callThis<uint32_t>(0x005B2980, S1, p + 6u);
    }
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 43, A(S2));
    uint32_t off;
    {
        const char* const c2 = CStr(S2);
        uint32_t len = 0;
        while (c2[len] != 0) ++len;
        const char* const s2 = CStr(S2);
        const char* const s1 = CStr(S1);
        off = (h2::callCdecl<uint32_t>(0x00619100, s1, s2, len) != 0) ? 0u : len;
    }
    if (CStr(S1)[off] == '\\' || CStr(S1)[off] == '/') ++off;
    WriterOpen(W, buf, 0u, 0u);
    h2::callThis<uint32_t>(0x0042AD80, W, 0u);
    h2::callThis<uint32_t>(0x0042BDC0, W, 0x40u);
    h2::callThis<uint32_t>(0x0042BF00, W, CStr(S1) + off);
    uint8_t bl = static_cast<uint8_t>(h2::callThis<uint32_t>(0x0042B2B0, W, a1, 1u));
    h2::callThis<uint32_t>(0x0042ACD0, W);

    WriterOpen(W, buf, 5u, 0x14u);
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C)) h2::vcall<uint32_t>(o, 35, A(W));
    h2::callThis<uint32_t>(0x00425D60, h2::rdp(self, 4), A(W));
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x18A0)) h2::vcall<uint32_t>(o, 15, A(W));
    if (void* const o = h2::gp(0x006A8C7C)) h2::vcall<uint32_t>(o, 52, A(W));
    h2::callThis<uint32_t>(0x0042AD80, W, 0xAu);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 34, A(W));
    h2::callThis<uint32_t>(0x0041C2B0, W);
    bl |= static_cast<uint8_t>(h2::callThis<uint32_t>(0x0042B2B0, W, a1, 3u));
    h2::callThis<uint32_t>(0x0042ACD0, W);

    WriterOpen(W, buf, 1u, 4u);
    h2::callThis<uint32_t>(0x0042AD80, W, 1u);
    h2::callThis<uint32_t>(0x0042BE00, W, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xB9C)));
    h2::callThis<uint32_t>(0x0042BDC0, W, h2::rd<uint32_t>(self, 0xB9D));
    h2::callThis<uint32_t>(0x0042BDC0, W, h2::rd<uint32_t>(self, 0x5D27));
    h2::callThis<uint32_t>(0x0042BE00, W, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xB98)));
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 0, A(W));
    h2::callThis<uint32_t>(0x0041CBD0, self, A(W));
    h2::callThis<uint32_t>(0x00420B80, self, A(W));
    bl |= static_cast<uint8_t>(h2::callThis<uint32_t>(0x0042B2B0, W, a1, 2u));
    h2::callThis<uint32_t>(0x0042ACD0, W);

    h2::callCdecl<uint32_t>(0x004029D0, buf);
    ResumeLoop(it);
    h2::callThis<uint32_t>(0x005B28D0, S2);
    const uint32_t r = h2::callThis<uint32_t>(0x005B28D0, S1);
    return (r & 0xFFFFFF00u) | bl;
}

} // namespace h2::impl
