// ZHITMAN2 vtable slot 393 -- 0x00519BD0 -- remember the "last hit by" geometry object: when the object changed (or is null), build a debug text (name, ids, flags) in a big string builder, store the
// object's name string at this+0xB8D and report the whole text through the engine's message registry.
//
//   uint32_t __thiscall ZHITMAN2_vf393(ZHITMAN2* this, void* hitObj);        // RET 4; EAX = see below (three kinds of exit)
//
// MSVC 6 C++ exception frame (push -1 / handler 0x00634541 / fs:[0]) NOT reproduced (not observable except while unwinding an exception). The frame is 0x4148 bytes reserved with
// `mov eax,0x4148 ; call 0x005A1750` (__chkstk: the compiler emits the same call for the array below; the lab runs the real chkstk). Frame layout: ONE byte array F[0x4148] with the listing's offsets
// (offset X <-> F[X-0x10]): +0x10 a dword `outVal` (initialised to 0, its address is handed to slot 34 of the scene com object; later its VALUE is a stack argument of vf71), +0x14 a 0x80-byte string
// object S, +0x94 a string builder object (ctor 0x005B1260, dtor 0x005B12D0; up to the frame end at +0x4158). R2: callees handed &outVal / &S / &builder may write up to the frame end / the next object /
// the frame end; the lab mocks write all of it.
//
// obj = 0x00422270(g_pSysInterface->0x98);                                            // __thiscall: &engine->0x1C4B (the scene com object), EAX = obj in full
// outVal = 0;  obj->vf34(0x00684994, &outVal);                                        // slot 34 (0x88), RET 8, result ignored
// if (hitObj == [this+0xB7D]) {                                                       // unaligned dword
//     if (hitObj == 0) { r = 0x005B2B40(this+0xB8D); if (r != 0) goto done(r); }       // strlen of the stored name; non-zero -> exit with EAX = r (the callee's full EAX)
//     else { r = cdecl 0x00619070([hitObj+0xA4], 0x005B3060(this+0xB8D)); if (r == 0) goto done(0); }    // string compare: equal -> nothing to do (EAX = 0)
// }
// 0x005B1260(&builder);                                                               // ctor
// if (hitObj != 0 && [hitObj+0xA4] != 0) {
//     0x005B0B20(&builder, 0x0068F80C, [hitObj+0xA4]);  0x005B0990(&builder, 0x0068F800, [this+0xB6D], 4);  0x005B0AE0(&builder, 0x0068F7F8, hitObj, 5);
//     0x005B0990(&builder, 0x0068F7EC, (uint16)[this+0x14B], 0x12);  0x005B0990(&builder, 0x0068F7E4, [hitObj+0x7C], 2);  0x005B0990(&builder, 0x0068F7DC, [hitObj+0x72], 2);
//     0x005B2980(&S, [hitObj+0xA4]);  0x005B2B60(this+0xB8D, &S);  0x005B28D0(&S);       // S = the name string, assigned to this+0xB8D, destroyed
//     vt = [this]; r = 0x004206E0(g_pSysInterface->0x98, 0x0068F7CC, 0, 0x0068F2CC, 0x1137);  vt[71](this, outVal, r, &builder);     // vf71 (0x11C), RET 0xC; its vtable is read BEFORE the 0x004206E0 call
// } else {
//     0x005B2980(&S, 0x006A537C);  0x005B2B60(this+0xB8D, &S);  0x005B28D0(&S);
// }
// r = 0x005B12D0(&builder);                                                           // dtor; its EAX is the function's
// done: [this+0xB7D] = hitObj; return EAX;                                            // (the early exits also store hitObj, unchanged)
//
// EAX AT THE RET: the builder destructor's EAX (path through the text), the strlen result of 0x005B2B40 (non-zero), or 0. Callee-EAX audit (tools/audit_callee_eax.py): 0x005B12D0 / 0x005B2B40 / 0x00619070 /
// 0x00422270 / every direct callee here write all of EAX on every path (the dtor ends with the result of a nested call), slot 71 of ZHITMAN2 (0x0043E460) too, slot 34 is irrelevant (result ignored): so a
// plain call returns the original's EAX and no entry-EAX preload is needed. The builder destructor's EAX is returned UNTOUCHED (it is the last call).
// Globals: g_pSysInterface (0x006A8C64) read twice (->0x98 each time).
// Unchecked by the lab: the real callees (all mocked: SEH-framed string classes, the message registry), the real __chkstk behaviour beyond what the lab ran, what the real callees write into the frame beyond
// their objects (the mocks write whole rooms), the EH unwinding. The original saves/restores EBX/EBP/ESI/EDI; ours leaves them to the ABI.
// Verified in the function lab (tests/lab/ZHITMAN2_vf393.cpp). Not hooked into the game.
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
inline void* PW(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t K(uintptr_t a) { return A(h2::gaddr(a)); }                 // the address of a string constant in .data
} // namespace

uint32_t __fastcall ZHITMAN2_vf393(void* self, void* /*edx*/, void* hitObj) {
    uint8_t F[0x4148];                                              // the original's local area: listing offset X <-> F[X - 0x10]
    auto at = [&](uint32_t x) -> uint8_t* { return F + (x - 0x10); };
    uint8_t* const outVal = at(0x10);
    uint8_t* const S = at(0x14);
    uint8_t* const builder = at(0x94);
    uint8_t* const nameStr = static_cast<uint8_t*>(self) + 0xB8D;
    uint32_t r;

    const uint32_t objp = h2::callThis<uint32_t>(0x00422270, rdp(h2::gp(0x006A8C64), 0x98));
    wr<uint32_t>(outVal, 0, 0u);
    h2::vcall<uint32_t>(PW(objp), 34, K(0x00684994), outVal);
    const uint32_t edi = A(hitObj);
    if (edi == rd<uint32_t>(self, 0xB7D)) {
        if (edi == 0u) {
            r = h2::callThis<uint32_t>(0x005B2B40, nameStr);
            if (r != 0u) { wr<uint32_t>(self, 0xB7D, edi); return r; }
        } else {
            const uint32_t ebp = rd<uint32_t>(hitObj, 0xA4);
            const uint32_t s = h2::callThis<uint32_t>(0x005B3060, nameStr);
            r = h2::callCdecl<uint32_t>(0x00619070, ebp, s);
            if (r == 0u) { wr<uint32_t>(self, 0xB7D, edi); return 0u; }
        }
    }
    h2::callThis<uint32_t>(0x005B1260, builder);
    if (edi != 0u && rd<uint32_t>(hitObj, 0xA4) != 0u) {
        h2::callThis<uint32_t>(0x005B0B20, builder, K(0x0068F80C), rd<uint32_t>(hitObj, 0xA4));
        h2::callThis<uint32_t>(0x005B0990, builder, K(0x0068F800), rd<uint32_t>(self, 0xB6D), 4u);
        h2::callThis<uint32_t>(0x005B0AE0, builder, K(0x0068F7F8), edi, 5u);
        h2::callThis<uint32_t>(0x005B0990, builder, K(0x0068F7EC), static_cast<uint32_t>(rd<uint16_t>(self, 0x14B)), 0x12u);
        h2::callThis<uint32_t>(0x005B0990, builder, K(0x0068F7E4), rd<uint32_t>(hitObj, 0x7C), 2u);
        h2::callThis<uint32_t>(0x005B0990, builder, K(0x0068F7DC), rd<uint32_t>(hitObj, 0x72), 2u);
        h2::callThis<uint32_t>(0x005B2980, S, rd<uint32_t>(hitObj, 0xA4));
        h2::callThis<uint32_t>(0x005B2B60, nameStr, S);
        h2::callThis<uint32_t>(0x005B28D0, S);
        void** const vt = reinterpret_cast<void**>(rdp(self, 0));                       // EBP = [ESI], read before the 0x004206E0 call
        r = h2::callThis<uint32_t>(0x004206E0, rdp(h2::gp(0x006A8C64), 0x98), K(0x0068F7CC), 0u, K(0x0068F2CC), 0x1137u);
        const uint32_t outv = rd<uint32_t>(outVal, 0);
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, void*)>(vt[71])(self, outv, r, builder);
    } else {
        h2::callThis<uint32_t>(0x005B2980, S, K(0x006A537C));
        h2::callThis<uint32_t>(0x005B2B60, nameStr, S);
        h2::callThis<uint32_t>(0x005B28D0, S);
    }
    r = h2::callThis<uint32_t>(0x005B12D0, builder);
    wr<uint32_t>(self, 0xB7D, edi);
    return r;
}

} // namespace h2::impl
