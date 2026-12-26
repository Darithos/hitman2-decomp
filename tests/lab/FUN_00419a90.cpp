// Differential test: FUN_00419a90 (0x00419A90) against the original code. __thiscall, no stack argument, plain RET; only AL is written: entryEax test (the original is entered
// through lab::EaxThunk with a random EAX, ours gets the same value as entryEax), full EAX compared.
// self: a 0x1900-byte block (+0x5F saved flag, +0x57 Window flag, +0x64/+0x68/+0x74/+0x8C/+0x90/+0x94 ints, +0x170C dev (mock object, slots 159 / 161 write their out dword),
// +0x1794 the name string (0x005B3060 mock returns g_path_19a90: "@..." or not), +0x18A0 an object whose +4 is the DrawDll string or 0).
// fs = [0x006A8C60] (globalPtr, MockVT): slot 13 exists = naked EAX pass-through (logs its entry EAX = fs's vtable), 12 size, 23 read (copies `size` bytes of the scripted text
// into the buffer), 5 open, 14 write (logs the handle, the count and the bytes written: frame addresses are never logged), 7 close.
// Direct mocks: 0x005A1407 sprintf (a small formatter that does what the CRT does for the formats used, %d / %s and literal text; logs the format address, the count and the bytes
// written), 0x005A0ED0 strchr, 0x00619100 _strnicmp (C locale fold A..Z, as the callee's C-locale path), 0x004DFA10 allocator (returns the buffer block, or 0 with the size = the
// address of the sink block: the original then stores the terminator there), 0x004029D0 free (naked pass-through, logs its entry EAX = the buffer).
// The text: 0..6 lines of keys (any case), unknown words, empty lines, values, "\r\n" / "\n" / "\r" / no terminator, sometimes a NUL inside.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include <cstring>
#include "../../src/engine/FUN_00419a90.cpp"

namespace {
alignas(16) uint8_t g_self_19a90[0x1900];
alignas(16) uint8_t g_dev_19a90[0x20];
alignas(16) uint8_t g_fs_19a90[0x20];
alignas(16) uint8_t g_dd_19a90[0x10];          // this+0x18A0 object
alignas(16) char    g_ddstr_19a90[0x30];       // its DrawDll string
alignas(16) char    g_path_19a90[0x20];
alignas(16) uint8_t g_buf_19a90[0x400];        // the allocator's block
alignas(16) uint8_t g_sink_19a90[0x10];        // the allocator returns 0: the terminator lands here
char     g_text_19a90[0x300];
uint32_t g_textLen_19a90 = 0;
uint32_t g_size_19a90 = 0;
bool     g_nullBuf_19a90 = false;

void logBytes_19a90(const void* p, uint32_t n) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    for (uint32_t i = 0; i < n && i < 0x200; ++i) lab::g_env.log.push_back(b[i]);
}

// fs slots (vtable 0x0063BA40 pop counts)
uint32_t __cdecl HV13_19a90(void* self, uint32_t name, uint32_t flag, uint32_t eaxIn) {
    lab::rec(13, self, name, flag, eaxIn);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return eaxIn;
    return (lab::ret32() & 0xFFFFFF00u) | ((r % 3 == 1) ? 0u : (1u + lab::ret32() % 255u));
}
__declspec(naked) void MV13_19a90() {         // RET 8, EAX at entry = the caller's EAX (the vtable)
    __asm {
        push eax
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        call HV13_19a90
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall MV12_19a90(void* self, void*, uint32_t name, uint32_t flag) { lab::rec(12, self, name, flag); return g_size_19a90; }
uint32_t __fastcall MV23_19a90(void* self, void*, uint32_t name, uint8_t* buf, uint32_t size, uint32_t a, uint32_t b) {
    lab::rec(23, self, name, (uint32_t)(uintptr_t)buf, size, a, b);
    if (buf != nullptr) std::memcpy(buf, g_text_19a90, size);
    return lab::ret32();
}
uint32_t __fastcall MV5_19a90(void* self, void*, uint32_t name) { lab::rec(5, self, name); return lab::ret32(); }
uint32_t __fastcall MV14_19a90(void* self, void*, uint32_t h, const void* p, uint32_t n) { lab::rec(14, self, h, n); logBytes_19a90(p, n); return lab::ret32(); }
uint32_t __fastcall MV7_19a90(void* self, void*, uint32_t h) { lab::rec(7, self, h); return lab::ret32(); }
// dev slots (receiver unknown: 1 and 2 arguments by the original's frame)
uint32_t __fastcall MV159_19a90(void* self, void*, uint32_t* p) { lab::rec(159, self, *p); *p = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall MV161_19a90(void* self, void*, uint32_t a, uint32_t* p) { lab::rec(161, self, a, *p); *p = lab::ret32(); return lab::ret32(); }

// direct callees
uint32_t __fastcall M5B3060_19a90(void* self, void*) { lab::rec(0x005B3060, self); return (uint32_t)(uintptr_t)g_path_19a90; }
uint32_t __cdecl MAlloc_19a90(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return g_nullBuf_19a90 ? 0u : (uint32_t)(uintptr_t)g_buf_19a90;
}
uint32_t __cdecl HFree_19a90(uint32_t p, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, p, eaxIn);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MFree_19a90() {        // __cdecl, one argument; EAX at entry = the caller's EAX
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HFree_19a90
        add  esp, 8
        ret
    }
}
uint32_t __cdecl MSprintf_19a90(char* dst, const char* fmt, uint32_t a, uint32_t b) {
    const uint32_t args[2] = {a, b};
    int k = 0;
    char* o = dst;
    for (const char* s = fmt; *s; ++s) {
        if (s[0] == '%' && s[1] == 'd') { char t[16]; std::snprintf(t, sizeof t, "%d", (int)args[k++]); for (char* q = t; *q; ++q) *o++ = *q; ++s; }
        else if (s[0] == '%' && s[1] == 's') { for (const char* q = (const char*)(uintptr_t)args[k++]; *q; ++q) *o++ = *q; ++s; }
        else *o++ = *s;
    }
    *o = 0;
    const uint32_t n = (uint32_t)(o - dst);
    lab::rec(0x005A1407, nullptr, (uint32_t)(uintptr_t)fmt, n);
    logBytes_19a90(dst, n + 1);
    return n;
}
uint32_t __cdecl MStrchr_19a90(const char* s, uint32_t ch) {
    lab::rec(0x005A0ED0, nullptr, ch);
    const char* r = std::strchr(s, (char)ch);
    lab::g_env.log.push_back(r ? (uint32_t)(r - s) : 0xFFFFFFFFu);
    return (uint32_t)(uintptr_t)r;
}
uint32_t __cdecl MStrnicmp_19a90(const char* a, const char* b, uint32_t n) {
    lab::rec(0x00619100, nullptr, (uint32_t)(uintptr_t)b, n);
    for (uint32_t i = 0; i < n; ++i) {
        uint8_t x = (uint8_t)a[i], y = (uint8_t)b[i];
        if (x >= 'A' && x <= 'Z') x += 0x20;
        if (y >= 'A' && y <= 'Z') y += 0x20;
        if (x != y) return x < y ? 0xFFFFFFFFu : 1u;
        if (x == 0) break;
    }
    return 0;
}

void BuildText_19a90(lab::Rng& r) {
    static const char* keys[] = {"Window", "Resolution", "DrawDll", "ColorDepth", "ShadowDetail", "TextureResolution",
                                 "WINDOW", "resolution", "drawdll", "Colordepth", "Shadow", "Texture", "Foo", "Bar", ""};
    static const char* vals[] = {"", " 640x480", " 1", " 32", "=7", " SomeDll.dll", "x"};
    static const char* ends[] = {"\r\n", "\n", "\r", "\r\n", "\n"};
    char* o = g_text_19a90;
    const uint32_t lines = r.below(7);
    for (uint32_t i = 0; i < lines; ++i) {
        for (const char* q = keys[r.below(15)]; *q; ++q) *o++ = *q;
        for (const char* q = vals[r.below(7)]; *q; ++q) *o++ = *q;
        if (i + 1 < lines || r.coin()) for (const char* q = ends[r.below(5)]; *q; ++q) *o++ = *q;
    }
    if (r.below(10) == 0 && o > g_text_19a90) g_text_19a90[r.below((uint32_t)(o - g_text_19a90))] = 0;   // a NUL inside the text
    g_textLen_19a90 = (uint32_t)(o - g_text_19a90);
}
} // namespace

LAB_TEST(0x00419A90, 973, FUN_00419a90) {
    lab::MockVT fsvt, devvt;
    fsvt.set(13, (void*)&MV13_19a90);
    fsvt.set(12, (void*)&MV12_19a90);
    fsvt.set(23, (void*)&MV23_19a90);
    fsvt.set(5, (void*)&MV5_19a90);
    fsvt.set(14, (void*)&MV14_19a90);
    fsvt.set(7, (void*)&MV7_19a90);
    devvt.set(159, (void*)&MV159_19a90);
    devvt.set(161, (void*)&MV161_19a90);
    lab::Scene sc;
    sc.add(g_self_19a90, sizeof g_self_19a90);
    sc.add(g_dev_19a90, sizeof g_dev_19a90);
    sc.add(g_dd_19a90, sizeof g_dd_19a90);
    sc.add(g_ddstr_19a90, sizeof g_ddstr_19a90);
    sc.add(g_path_19a90, sizeof g_path_19a90);
    sc.add(g_buf_19a90, sizeof g_buf_19a90);
    sc.add(g_sink_19a90, sizeof g_sink_19a90);
    sc.globalPtr(0x006A8C60, g_fs_19a90, sizeof g_fs_19a90);
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060_19a90);
    cm.mock(0x004DFA10, (void*)&MAlloc_19a90);
    cm.mock(0x005A1407, (void*)&MSprintf_19a90);
    cm.mock(0x005A0ED0, (void*)&MStrchr_19a90);
    cm.mock(0x00619100, (void*)&MStrnicmp_19a90);
    cm.mock(0x004029D0, (void*)&MFree_19a90);
    cm.sites({0x00419AB6, 0x00419AF0, 0x00419B73, 0x00419B89, 0x00419BA2, 0x00419BBB, 0x00419BD4, 0x00419C85, 0x00419C98, 0x00419CE3,
              0x00419D7C, 0x00419DB0, 0x00419DD8, 0x00419DFE, 0x00419E3D});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::EaxThunk th(0x00419A90);
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = th.as<Fn>();
    long early = 0, noAt = 0, missing = 0, nullBuf = 0, full = 0;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_19a90, sizeof g_self_19a90);
        lab::fill(c.rng, g_dev_19a90, sizeof g_dev_19a90);
        lab::fill(c.rng, g_fs_19a90, sizeof g_fs_19a90);
        lab::fill(c.rng, g_dd_19a90, sizeof g_dd_19a90);
        lab::fill(c.rng, g_buf_19a90, sizeof g_buf_19a90);
        lab::fill(c.rng, g_sink_19a90, sizeof g_sink_19a90);
        lab::putp(g_fs_19a90, 0, fsvt.slot);
        lab::putp(g_dev_19a90, 0, devvt.slot);
        const uint32_t sel = c.rng.below(16);
        g_self_19a90[0x5F] = (sel == 0) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        g_self_19a90[0x57] = c.rng.coin() ? 0 : (uint8_t)c.rng.u32();
        for (uint32_t off : {0x64u, 0x68u, 0x74u, 0x8Cu, 0x90u, 0x94u})
            lab::put32(g_self_19a90, off, c.rng.coin() ? c.rng.below(2000) : c.rng.u32());   // long values: "%dx%d" overflows its 16 bytes
        lab::putp(g_self_19a90, 0x170C, g_dev_19a90);
        lab::putp(g_self_19a90, 0x18A0, g_dd_19a90);
        std::snprintf(g_ddstr_19a90, sizeof g_ddstr_19a90, "Dll%u.dll", c.rng.below(100000));
        lab::putp(g_dd_19a90, 4, c.rng.below(4) == 0 ? nullptr : g_ddstr_19a90);
        std::snprintf(g_path_19a90, sizeof g_path_19a90, "%shitman2.ini", (sel == 1) ? "" : "@");
        BuildText_19a90(c.rng);
        g_nullBuf_19a90 = (sel == 2);
        g_size_19a90 = g_nullBuf_19a90 ? (uint32_t)(uintptr_t)(g_sink_19a90 + c.rng.below(8)) : g_textLen_19a90;
        early += sel == 0;
        noAt += sel == 1;
        nullBuf += sel == 2;
        full += sel > 2;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(g_self_19a90); },
                  [&] { return h2::impl::FUN_00419a90(g_self_19a90, k); });
    }
    (void)missing;
    printf("  00419A90: saved-flag %ld, no '@' %ld, null buffer %ld, full %ld\n", early, noAt, nullBuf, full);
}
