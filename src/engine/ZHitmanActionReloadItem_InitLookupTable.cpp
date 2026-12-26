// ZHitmanActionReloadItem_InitLookupTable -- 0x00525690 -- zhitman2actions.cpp: ZHitmanActionReloadItem::InitLookupTable() (PS2 twin, string / high match): fills, once, the static
// reload-animation lookup table of 24 records of 0x30 bytes at 0x0068FCF8 (its address is stored in the global 0x006AFD7C, the "done" flag is the byte 0x006AFD78) and sorts it.
//   if (byte [0x006AFD78]) return;                       // already built (EAX: only AL written = the flag)
//   [0x006AFD7C] = 0x0068FCF8;
//   for (off = 0; off < 0x480; off += 0x30) {            // signed `jl`
//       rec = [0x006AFD7C] + off;                        // re-read each pass (read after g_pSysInterface, before the calls)
//       H = 0x00422270([g_pSysInterface+0x98]) ; v = 0 ; H->vf34(0x006894B0, &v) (+0x88, 2 args: reads a reference into v) ;
//       item = 0x00424330([g_pSysInterface+0x98], v)->vf144(rec[0], 0) (+0x240, 2 args: the child named rec[0]) ;
//       if (!item) continue;
//       rec[0x1C] = item->vf219() ; rec[0x20] = vf218() ; rec[0x24] = vf217() ; rec[0x28] = vf223() ; rec[0x2C] = vf224() ;      (+0x36C / 0x368 / 0x364 / 0x37C / 0x380)
//       name = rec[0] (re-read before every compare) ; strcmp = 0x00619070 (__cdecl, 2 args) ;
//       if (!strcmp(name, 0x0068EBE8))      { rec[0x1C] = vf220() ; rec[0x20] = vf221() ; }                                      (+0x370 / 0x374)
//       else if (!strcmp(name, 0x0068EC68)) { rec[0x1C] = vf222() ; }                                                            (+0x378)
//       else if (!strcmp(name, 0x00690228) || !strcmp(name, 0x00690200)) { rec[0x1C] = vf220() ; rec[0x20] = vf222() ; rec[0x28] = vf221() ; rec[0x2C] = vf223() ; }
//       else if (!strcmp(name, 0x006901F0)) { rec[0x1C] = vf222() ; }
//       else if (!strcmp(name, 0x00690178)) { rec[0x1C] = vf222() ; }
//   }
//   qsort([0x006AFD7C], 0x18, 0x30, 0x00525670) (0x005A23B4, __cdecl, 4 args) ; byte [0x006AFD78] = 1 ;
//
//   uint32_t __cdecl-like static function, plain RET, no stack argument; ECX is not an input (`push ecx` only reserves the local v). Declared __fastcall(/*ecx*/, entryEax) for EAX.
//   EAX AT THE RET: built path: whatever qsort 0x005A23B4 leaves (callee-EAX rule: called through the naked preload thunk below, which enters it with EAX = the table address as
//   the original does); already-built path: entryEax with AL = the flag byte (`mov al,[0x006AFD78]`; no other EAX write).
//   No caller check was possible beyond the asm (called once at start-up).
// Receivers: H (0x00422270's result: receiver unknown slot 34), the object of 0x00424330 (receiver unknown slot 144), item (receiver unknown slot 217..224; the prep lists slots
// 217 / 218 / 219 / 220 as ZItemWeapon / ZItemContainer (and CHM2ButtonCustom / ZScrollArea) family candidates with different pop counts: the original pushes NOTHING for any of
// them and keeps no frame pointer, so only pop-0 slots keep the original itself balanced; the C++ calls pass no argument as the original).
// pad 0x005256AD (3 bytes, `lea ecx,[ecx]` filler before the loop head, executed once): not reproduced.
// Globals: 0x006AFD78 (byte flag, read / written), 0x006AFD7C (table pointer, written then read 25 times), g_pSysInterface 0x006A8C64 (pointer, read twice per pass); the table at
// 0x0068FCF8 (0x480 bytes of .data) is written through the pointer. Size 497. Verified in tests/lab/ZHitmanActionReloadItem_InitLookupTable.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uint32_t ZHitmanActionReloadItem_InitLookupTable_tgt;
uintptr_t __cdecl H_Resolve_ZHitmanActionReloadItem_InitLookupTable(uintptr_t a) { return h2::resolveCall(a); }
__declspec(naked) void __stdcall ZHitmanActionReloadItem_InitLookupTable_Resolve(uintptr_t /*a*/) {
    __asm {
        pushad
        push dword ptr [esp + 36]
        call H_Resolve_ZHitmanActionReloadItem_InitLookupTable
        add  esp, 4
        mov  dword ptr [ZHitmanActionReloadItem_InitLookupTable_tgt], eax
        popad
        ret  4
    }
}
// qsort(table, 0x18, 0x30, 0x00525670) entered with EAX = table as in the original (0x0052585E..0x00525872); returns qsort's EAX unchanged.
__declspec(naked) uint32_t __cdecl ZHitmanActionReloadItem_InitLookupTable_Sort(uint32_t /*table*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        push 0x00525670
        push 0x30
        push 0x18
        push eax
        push 0x005A23B4
        call ZHitmanActionReloadItem_InitLookupTable_Resolve
        call dword ptr [ZHitmanActionReloadItem_InitLookupTable_tgt]
        add  esp, 0x10
        ret
    }
}
uint32_t ZHitmanActionReloadItem_InitLookupTable_Cmp(uint8_t* rec, uint32_t s) {
    return h2::callCdecl<uint32_t>(0x00619070, h2::rd<uint32_t>(rec, 0), s);
}
} // namespace

uint32_t __fastcall ZHitmanActionReloadItem_InitLookupTable(void* /*ecx*/, uint32_t entryEax) {
    const uint8_t done = h2::g<uint8_t>(0x006AFD78);
    if (done != 0) return (entryEax & 0xFFFFFF00u) | done;
    h2::gset<uint32_t>(0x006AFD7C, 0x0068FCF8u);
    for (int32_t off = 0; off < 0x480; off += 0x30) {
        void* sys = h2::gp(0x006A8C64);
        uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006AFD7C) + off));
        void* const h = reinterpret_cast<void*>(h2::callThis<uint32_t>(0x00422270, h2::rdp(sys, 0x98)));
        uint32_t v = 0;
        h2::vcall<uint32_t>(h, 34, 0x006894B0u, &v);
        sys = h2::gp(0x006A8C64);
        void* const o = reinterpret_cast<void*>(h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), v));
        void* const item = reinterpret_cast<void*>(h2::vcall<uint32_t>(o, 144, h2::rd<uint32_t>(rec, 0), 0u));
        if (item == nullptr) continue;
        h2::wr<uint32_t>(rec, 0x1C, h2::vcall<uint32_t>(item, 219));
        h2::wr<uint32_t>(rec, 0x20, h2::vcall<uint32_t>(item, 218));
        h2::wr<uint32_t>(rec, 0x24, h2::vcall<uint32_t>(item, 217));
        h2::wr<uint32_t>(rec, 0x28, h2::vcall<uint32_t>(item, 223));
        h2::wr<uint32_t>(rec, 0x2C, h2::vcall<uint32_t>(item, 224));
        if (ZHitmanActionReloadItem_InitLookupTable_Cmp(rec, 0x0068EBE8u) == 0) {
            h2::wr<uint32_t>(rec, 0x1C, h2::vcall<uint32_t>(item, 220));
            h2::wr<uint32_t>(rec, 0x20, h2::vcall<uint32_t>(item, 221));
        } else if (ZHitmanActionReloadItem_InitLookupTable_Cmp(rec, 0x0068EC68u) == 0) {
            h2::wr<uint32_t>(rec, 0x1C, h2::vcall<uint32_t>(item, 222));
        } else if (ZHitmanActionReloadItem_InitLookupTable_Cmp(rec, 0x00690228u) == 0 || ZHitmanActionReloadItem_InitLookupTable_Cmp(rec, 0x00690200u) == 0) {
            h2::wr<uint32_t>(rec, 0x1C, h2::vcall<uint32_t>(item, 220));
            h2::wr<uint32_t>(rec, 0x20, h2::vcall<uint32_t>(item, 222));
            h2::wr<uint32_t>(rec, 0x28, h2::vcall<uint32_t>(item, 221));
            h2::wr<uint32_t>(rec, 0x2C, h2::vcall<uint32_t>(item, 223));
        } else if (ZHitmanActionReloadItem_InitLookupTable_Cmp(rec, 0x006901F0u) == 0) {
            h2::wr<uint32_t>(rec, 0x1C, h2::vcall<uint32_t>(item, 222));
        } else if (ZHitmanActionReloadItem_InitLookupTable_Cmp(rec, 0x00690178u) == 0) {
            h2::wr<uint32_t>(rec, 0x1C, h2::vcall<uint32_t>(item, 222));
        }
    }
    const uint32_t r = ZHitmanActionReloadItem_InitLookupTable_Sort(h2::g<uint32_t>(0x006AFD7C));
    h2::gset<uint8_t>(0x006AFD78, 1);
    return r;
}

} // namespace h2::impl
