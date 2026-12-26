// FUN_00538890 -- 0x00538890 -- guimain.cpp: validates the list of 0x54-byte entries at this+0x170 (count this[0x16C]; entry: +0x10 object handle, +0x14 name of up to 0x40 bytes)
// against the geometry g = GeomRefToPtr(this[0x72]). For each entry: o = 0x0040D7D0(handle) (handle -> object); when o exists, its name [o+0xA4] equals the entry's name and
// o->vf33(g) answers AL == 0, the entry is kept and announced: a 0x48-byte record {handle, name} is built in the frame and passed to [this+0xC20]->vf60(&rec) when the name is not
// empty, and the entry is copied (0x15 dwords) into a frame array; when vf33 answers AL != 0 the entry is kept silently; otherwise (no object, or another name) the entry is
// removed: a second frame record {handle, name} is built, the LAST entry is copied over it (count - 1, swap-remove, the index stays) and [this+0xC20]->vf60(&rec2) is called.
// Afterwards every copied entry is passed to 0x00539010(this, &copy) in order.
//
//   uint32_t __thiscall FUN_00538890(void* this);   // plain RET, no stack argument (ECX read first)
//   EAX AT THE RET: g (the GeomRefToPtr result) when the list is empty; else the last 0x00539010 result when an entry was copied; else the final loop index (= the remaining count,
//   `inc eax` of the loop compare). 0x00539010 always writes EAX (it returns the result of 0x005390C0, entered with the EAX of 0x0040D7D0, which writes all of EAX on both paths).
//
// Frame (R2): the original's 0xB30-byte frame holds the record {handle, name} at F+0x20 (0x48 bytes), the second record at F+0x68 (0x48 bytes) and the copy array at F+0xB0
// (0xA80 bytes = 32 entries) after the loop variables; the three are kept in ONE frame array in the same order, so a callee that writes past a record pointer has the same room.
// Calls: 0x00424330 GeomRefToPtr (__thiscall on [g_pSysInterface+0x98], RET 4); 0x0040D7D0 (ECX = the handle, no stack argument, plain RET); 0x00539010 (__thiscall RET 4);
// o->vf33 (+0x84, one argument, AL tested; receiver unknown slot 33, pops 1 by the original's stack balance); [this+0xC20]->vf60 (+0xF0, one argument; receiver unknown slot 60).
// The inlined string compare (two bytes per step, only equal / not equal is used), the two inlined strcpy byte loops and the two `rep movsd` (0x15 dwords) are C++ loops.
// pad 0053890F(1 byte `nop`, executed), 0053892A(6 bytes `lea ebx,[ebx]`, executed), 00538AA9(7 bytes `lea esp,[esp]`, executed) are not reproduced.
// Globals: g_pSysInterface 0x006A8C64 read once (unchecked).
// Verified in the function lab (tests/lab/FUN_00538890.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
void FUN_00538890_StrCpy(uint8_t* d, const uint8_t* s) {
    uint8_t c;
    do {
        c = *s++;
        *d++ = c;
    } while (c != 0);
}
void FUN_00538890_Copy15(uint8_t* d, const uint8_t* s) {
    for (int k = 0; k < 0x15; ++k) h2::wr<uint32_t>(d, 4 * k, h2::rd<uint32_t>(s, 4 * k));
}
} // namespace

uint32_t __fastcall FUN_00538890(void* self, void* /*edx*/) {
    uint8_t* const p = (uint8_t*)self;
    alignas(4) uint8_t fr[0xB10];          // F+0x20 .. F+0xB30 of the original's frame
    uint8_t* const rec = fr;               // F+0x20
    uint8_t* const rec2 = fr + 0x48;       // F+0x68
    uint8_t* const arr = fr + 0x90;        // F+0xB0
    const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
    const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    uint32_t eax = g;
    uint32_t n = 0;
    if (h2::rd<uint32_t>(self, 0x16C) != 0) {
        uint8_t* wp = arr;
        uint8_t* e = p + 0x170;
        uint32_t i = 0;
        do {
            void* const o = (void*)(uintptr_t)h2::callThis<uint32_t>(0x0040D7D0, (void*)(uintptr_t)h2::rd<uint32_t>(e, 0x10));
            bool remove = true;
            if (o != nullptr) {
                const uint8_t* a = e + 0x14;
                const uint8_t* b = (const uint8_t*)h2::rdp(o, 0xA4);
                bool same = true;
                for (;;) {
                    const uint8_t ca = a[0];
                    if (ca != b[0]) { same = false; break; }
                    if (ca == 0) break;
                    const uint8_t cb = a[1];
                    if (cb != b[1]) { same = false; break; }
                    a += 2;
                    b += 2;
                    if (cb == 0) break;
                }
                if (same) {
                    remove = false;
                    if ((uint8_t)h2::vcall<uint32_t>(o, 33, g) == 0) {
                        FUN_00538890_StrCpy(rec + 4, e + 0x14);
                        h2::wr<uint32_t>(rec, 0, h2::rd<uint32_t>(e, 0x10));
                        if (rec[4] != 0) h2::vcall<uint32_t>(h2::rdp(self, 0xC20), 60, rec);
                        FUN_00538890_Copy15(wp, e);
                        ++n;
                        wp += 0x54;
                    }
                }
            }
            if (remove) {
                FUN_00538890_StrCpy(rec2 + 4, e + 0x14);
                h2::wr<uint32_t>(rec2, 0, h2::rd<uint32_t>(e, 0x10));
                const uint32_t cnt = h2::rd<uint32_t>(self, 0x16C) - 1;
                h2::wr<uint32_t>(self, 0x16C, cnt);
                FUN_00538890_Copy15(e, p + 0x170 + cnt * 0x54);
                h2::vcall<uint32_t>(h2::rdp(self, 0xC20), 60, rec2);
                --i;
                e -= 0x54;
            }
            ++i;
            e += 0x54;
        } while (i != h2::rd<uint32_t>(self, 0x16C));
        eax = i;
    }
    for (uint32_t j = 0; j < n; ++j) eax = h2::callThis<uint32_t>(0x00539010, self, arr + j * 0x54);
    return eax;
}

} // namespace h2::impl
