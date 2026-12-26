// FUN_005b8c50 -- 0x005B8C50 -- iozip.cpp: removes entries from a doubly linked entry list and frees the index table.
// List: this->0x18 head, this->0x1C tail; entry: +0x00 owner (holds the head / tail fields), +0x04 prev, +0x08 next,
// +0x0C payload. Index table: this->0x14 (dword array), this->0x10 its count.
//   n < 0  : every entry is unlinked, its payload and the entry freed;
//   n >= 0 : if n >= count the table is rebuilt (old table freed, count = this->vf011(), new table allocated
//            (count * 4 bytes), filled from the list); if n < count, entry table[n] (when non-null) is unlinked, its payload
//            freed by 0x005B5E30 (payload in ECX) and the entry freed.
//   finally the table is freed (when non-null) and table / count cleared.
// Allocation / free: the allocator object A = [0x006A8C58] (reached through the .rdata dword 0x006643CC): A->vf001(size)
// (RET 4) / A->vf003(p) (RET 4), or the CRT 0x005A0D7B(size & 0x1FFFFFFF) / 0x005A0D12(p) (cdecl, 1 arg) when A is null.
//
//   uint32_t __thiscall FUN_005b8c50(Zip* this, int n);                                      // RET 4
//
// EAX at return: the result of the final free of the table (A->vf003 or 0x005A0D12), or 0 when the table pointer is null
// (EAX = the loaded null). Callee-EAX rule: the final free is entered with EAX = the table pointer, as in the original
// (naked preload thunks below), so a callee that leaves EAX untouched gives the same value.
// pad 0x005B8D4B (1 byte nop) + 0x005B8D4C (4 bytes lea esp,[esp]) before the fill loop: executed in the original only.
// Verified in the function lab (tests/lab/FUN_005b8c50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
uintptr_t __cdecl Zip8c50_Resolve(uintptr_t a) { return h2::resolveCall(a); }

// __cdecl(obj, eaxIn, p): obj->vf003(p) (callee pops 4) entered with EAX = eaxIn.
__declspec(naked) uint32_t __cdecl Zip8c50_Vf3Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*p*/) {
    __asm {
        push dword ptr [esp + 12]
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0Ch]
        ret
    }
}
// __cdecl(target, eaxIn, p): the cdecl function at `target` called with one argument and EAX = eaxIn.
__declspec(naked) uint32_t __cdecl Zip8c50_CdeclEax(uintptr_t /*target*/, uint32_t /*eaxIn*/, uint32_t /*p*/) {
    __asm {
        push dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 12]
        call dword ptr [esp + 8]
        add  esp, 4
        ret
    }
}

inline void* Allocator() { return h2::rdp((const void*)(uintptr_t)h2::g<uint32_t>(0x006643CC), 0); }

void FreeMid(uint32_t p) {
    void* a = Allocator();
    if (a) h2::vcall<uint32_t>(a, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12u, p);
}

void Unlink(uint8_t* e) {
    uint8_t* prev = (uint8_t*)rdp(e, 0x04);
    if (prev) wr<uint32_t>(prev, 0x08, rd<uint32_t>(e, 0x08));
    else wr<uint32_t>(rdp(e, 0x00), 0x18, rd<uint32_t>(e, 0x08));
    uint8_t* next = (uint8_t*)rdp(e, 0x08);
    if (next) wr<uint32_t>(next, 0x04, rd<uint32_t>(e, 0x04));
    else wr<uint32_t>(rdp(e, 0x00), 0x1C, rd<uint32_t>(e, 0x04));
}
} // namespace

uint32_t __fastcall FUN_005b8c50(void* self, void* /*edx*/, int32_t n) {
    if (n < 0) {
        uint8_t* e;
        while ((e = (uint8_t*)rdp(self, 0x18)) != nullptr) {
            Unlink(e);
            const uint32_t v = rd<uint32_t>(e, 0x0C);
            wr<uint32_t>(e, 0x08, 0u);
            wr<uint32_t>(e, 0x04, 0u);
            FreeMid(v);
            FreeMid((uint32_t)(uintptr_t)e);
        }
    } else {
        bool doEntry = true;
        uint32_t table = rd<uint32_t>(self, 0x14);
        if (n >= rd<int32_t>(self, 0x10)) {
            if (table) FreeMid(table);
            const uint32_t cnt = h2::vcall<uint32_t>(self, 11);   // this->vf011 (vtable +0x2C), no stack argument
            wr<uint32_t>(self, 0x10, cnt);
            void* a = Allocator();
            uint32_t p;
            if (a) p = h2::vcall<uint32_t>(a, 1, cnt << 2);
            else p = h2::callCdecl<uint32_t>(0x005A0D7Bu, (cnt << 2) & 0x1FFFFFFFu);
            wr<uint32_t>(self, 0x14, p);
            uint32_t e = rd<uint32_t>(self, 0x18);
            for (uint32_t off = 0; e != 0; off += 4) {
                wr<uint32_t>(rdp(self, 0x14), off, e);
                e = rd<uint32_t>((const void*)(uintptr_t)e, 0x08);
            }
            if (n >= rd<int32_t>(self, 0x10)) doEntry = false;
            else table = rd<uint32_t>(self, 0x14);
        }
        if (doEntry) {
            uint8_t* e = (uint8_t*)(uintptr_t)rd<uint32_t>((const void*)(uintptr_t)table, (size_t)n * 4u);
            if (e) {
                Unlink(e);
                const uint32_t v = rd<uint32_t>(e, 0x0C);
                wr<uint32_t>(e, 0x08, 0u);
                wr<uint32_t>(e, 0x04, 0u);
                h2::callThis<uint32_t>(0x005B5E30u, (void*)(uintptr_t)v);   // payload in ECX
                FreeMid((uint32_t)(uintptr_t)e);
            }
        }
    }
    const uint32_t table = rd<uint32_t>(self, 0x14);
    if (!table) {
        wr<uint32_t>(self, 0x10, 0u);
        return 0u;
    }
    void* a = Allocator();
    uint32_t r;
    if (a) r = Zip8c50_Vf3Eax(a, table, table);
    else r = Zip8c50_CdeclEax(Zip8c50_Resolve(0x005A0D12u), table, table);
    wr<uint32_t>(self, 0x14, 0u);
    wr<uint32_t>(self, 0x10, 0u);
    return r;
}

} // namespace h2::impl
