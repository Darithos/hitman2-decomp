// ZHITMAN2_ApplyHitZoneDamage -- 0x0051ABE0 -- work out which hit zone a hit landed in, look up that zone's damage multiplier and apply (damage * multiplier) with 0x0051AD90.
//
//   uint32_t __thiscall ZHITMAN2_ApplyHitZoneDamage(ZHITMAN2* this, float damage, void* hitPos, void* a3, uint32_t zoneArg);     // RET 0x10; EAX = the 0x0051AD90 result
//   (the Ghidra decompile is wrong about the arguments: a1 is the float damage multiplied at the end, a2/a3 go to vf217, a4 is tested for zero and its low byte is the zone)
//
// if ((AL) this.vf319() != 0) {                                                            (slot 319 = [vtbl+0x4FC], no args, only AL is tested: `mov al,[ecx+0x3DC]; ret`)
//     vt = this->vtbl;  engine = [g_pSysInterface 0x006A8C64] + 0x98;                      (the vtable pointer is read BEFORE the next call and used after it: EDI)
//     id = 0x004206E0(engine, 0x0068F82C, 0, 0x0068F2CC, 0x1336);                          (RegisterZMsg: __thiscall, RET 0x10; EAX = the ushort id in a full write)
//     vt[0x11C/4](this, this->+0x1218 /*read after the call*/, id, 0);                     (RET 0xC: the fifth `push 0` of the original, hoisted before the 4 arguments, is its third argument)
// }
// com = 0x00422270([g_pSysInterface] + 0x98);  L1 = 0;  com.vf34(0x00688A04, &L1);           (GetSceneCom = engine+0x1C4B, RET 0; slot 34 = [vtbl+0x88], 2 args, RET 8; L1 is the dword at ESP0+0x10)
// edi = L1 (read after the call);  vt = this->vtbl;  engine = [g_pSysInterface] + 0x98 (read again);
// id = 0x004206E0(engine, 0x006889F8, 0, 0x0068F2CC, 0x1338);   vt[0x11C/4](this, edi, id, 0xFFFFFFFF);
// if (this->+0x1160 (byte) != 0) { this->+0x440 = this->+0x440 & 0xFFFFFBFF;  this->+0x1160 = 0; }         (the flags are read before the byte store, stored after it)
// if (this->+0x440 & 0x800) this.vf344(0);                                                  (slot 344 = [vtbl+0x560], RET 4; the flags are re-read)
// if (a4 == 0) { p = this.vf217(&a4slot, a2, a3);  L0.word = *(uint16_t*)p; }                (slot 217 = [vtbl+0x364], RET 0xC: the first argument is the ADDRESS of the stack slot that held a4 (the callee writes a
//                                                                                              2-byte zone/flag pair there and returns that pointer); only the 2 low bytes of L0 are written)
// else            { L0.byte0 = (uint8_t)a4;  L0.byte1 = 1; }
// r = this.vf359(&L0, 0, 0);                                                                (slot 359 = [vtbl+0x59C], RET 0xC: returns a string pointer; reads the two bytes of L0)
// this.vf298(r);                                                                            (slot 298 = [vtbl+0x4A8], RET 4: r is pushed in full)
// al = L0.byte0 (re-read after the calls);
// if (this->+0xC97 (dword, unaligned) == 1 && (al == 2 || al == 3)) { x = this->+0xD14;  L0.byte0 = 1; }
// else if (al == 2 || al == 3) x = this->+0xD18;  else x = this->+0xD14;
// [g_pSysInput 0x006A8C68].vf18(0, x);                                                      (slot 18 = [vtbl+0x48], 2 args, RET 8, EAX unused)
// zone = *(uint32_t*)&L0;                                                                    (4 bytes at ESP0+0xC: the two L0 bytes + 2 UNINITIALISED stack bytes; 0x00484990 reads only the low byte)
// f = 0x00484990(this, zone) * damage;   out = (float)f;                                     (0x00484990: __thiscall RET 4, float in ST0 = this+0x413.. [zone 0..9]; FMUL m32 on the live ST0 then FSTP m32:
//                                                                                              ONE naked thunk does call + FMUL + FSTP so ST0 is never rounded in between)
// return 0x0051AD90(this, out);                                                             (__thiscall RET 4; EAX = its result in full; the callee writes EAX on every path, audit)
//
// EAX AT THE RET: the full result of 0x0051AD90. Callee-EAX: 0x0051AD90 / 0x00484990 / 0x004206E0 / 0x00422270 and the slot targets 71, 217, 298, 344, 359 of the ZHITMAN2 class chain write EAX
// on every path (audit_callee_eax: only slot 319 -> 0x0045B790 is 'leaky', it writes AL and only AL is tested). The 0x004206E0 / vf359 results are pushed as full dwords.
// R2: the original's locals are 8 bytes (sub esp,8): L0 (the 2-byte zone pair, +0) and L1 (one dword, +4) in one 8-byte array here; a callee given &L0 may write up to 8 bytes (to the return address).
// Things the lab could not check: the pop counts of slot 34 of the scene com object, slot 18 of the g_pSysInput object and slot 319 (their classes are not in data/vtables_raw.json: arg counts inferred from
// the pushes); the room above the a4 argument slot (the original lets vf217 write there; here it is a local dword, 2 bytes are written by the real callee); the two uninitialised bytes of `zone`;
// g_pSysInterface / g_pSysInput are dereferenced unchecked.
// Verified in the function lab (tests/lab/ZHITMAN2_ApplyHitZoneDamage.cpp, at FNLAB_PC=24, 53 and 64). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline void* Q(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
// call fn(this = self, zone) [0x00484990: __thiscall, RET 4, float in ST0] ; fmul dword ptr [pa1] ; fstp dword ptr [pout]
__declspec(naked) void __stdcall ZHITMAN2_ApplyHitZoneDamage_ZoneMul(uintptr_t fn, void* self, uint32_t zone, const uint32_t* pa1, uint32_t* pout) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        mov  eax, [esp + 16]
        fmul dword ptr [eax]
        mov  eax, [esp + 20]
        fstp dword ptr [eax]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_ApplyHitZoneDamage(void* self, void* /*edx*/, uint32_t damageBits, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(self, 319)) != 0) {
        void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
        void** const vt = static_cast<void**>(rdp(self, 0));                    // EDI: read before the call, used after it
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine, h2::gaddr(0x0068F82C), 0u, h2::gaddr(0x0068F2CC), 0x1336u);
        const uint32_t v1218 = rd<uint32_t>(self, 0x1218);
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(vt[0x11C / 4])(self, v1218, id, 0u);
    }

    uint8_t frame[8];                                                           // the original's locals: L0 (zone pair) at +0, L1 at +4
    void* const eng0 = rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = Q(h2::callThis<uint32_t>(0x00422270, eng0));
    wr<uint32_t>(frame, 4, 0u);
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00688A04), frame + 4);
    void* const sys2 = h2::gp(0x006A8C64);
    void* const eng2 = rdp(sys2, 0x98);
    const uint32_t edi = rd<uint32_t>(frame, 4);                                // L1, read after the call
    void** const vt2 = static_cast<void**>(rdp(self, 0));                       // EBX: read before the call, used after it
    const uint32_t id2 = h2::callThis<uint32_t>(0x004206E0, eng2, h2::gaddr(0x006889F8), 0u, h2::gaddr(0x0068F2CC), 0x1338u);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(vt2[0x11C / 4])(self, edi, id2, 0xFFFFFFFFu);

    if (rd<uint8_t>(self, 0x1160) != 0) {
        const uint32_t f = rd<uint32_t>(self, 0x440) & 0xFFFFFBFFu;
        wr<uint8_t>(self, 0x1160, 0);
        wr<uint32_t>(self, 0x440, f);
    }
    if ((rd<uint32_t>(self, 0x440) & 0x800u) != 0) h2::vcall<uint32_t>(self, 344, 0u);

    uint32_t a4slot = a4;                                                       // the original's stack slot of a4: vf217 gets its address
    if (a4 == 0) {
        void* const p = Q(h2::vcall<uint32_t>(self, 217, &a4slot, a2, a3));
        wr<uint16_t>(frame, 0, rd<uint16_t>(p, 0));
    } else {
        wr<uint8_t>(frame, 0, static_cast<uint8_t>(a4));
        wr<uint8_t>(frame, 1, 1);
    }
    const uint32_t r359 = h2::vcall<uint32_t>(self, 359, frame, 0u, 0u);
    h2::vcall<uint32_t>(self, 298, r359);

    const uint8_t al = rd<uint8_t>(frame, 0);                                   // re-read after the calls
    uint32_t x;
    if (rd<uint32_t>(self, 0xC97) == 1u && (al == 2 || al == 3)) {
        x = rd<uint32_t>(self, 0xD14);
        wr<uint8_t>(frame, 0, 1);
    } else if (al == 2 || al == 3) {
        x = rd<uint32_t>(self, 0xD18);
    } else {
        x = rd<uint32_t>(self, 0xD14);
    }
    h2::vcall<uint32_t>(h2::gp(0x006A8C68), 18, 0u, x);

    const uint32_t zone = rd<uint32_t>(frame, 0);
    uint32_t out;
    ZHITMAN2_ApplyHitZoneDamage_ZoneMul(h2::resolveCall(0x00484990), self, zone, &damageBits, &out);
    return h2::callThis<uint32_t>(0x0051AD90, self, out);
}

} // namespace h2::impl
