#!/usr/bin/env python3
"""Compare the live entity-allocation sizes recorded by the hook (h2re_alloc.txt) with the class sizes decoded from the
binary (data/classes.json). Confirms two things at once: that the hook sees real traffic, and that the decoded class
sizes are right (every allocation size should belong to a known class).

Usage: python -I tools/check_alloc_stats.py [path/to/h2re_alloc.txt]
"""
import collections
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main():
    p = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("h2re_alloc.txt")
    if not p.exists():
        print(f"no stats file at {p}: the hook did not record anything yet")
        return 1
    classes = json.loads((ROOT / "data" / "classes.json").read_text())["classes"]
    by_size = collections.defaultdict(list)
    for name, c in classes.items():
        by_size[int(c["size"], 16)].append(name)

    header, rows = "", []
    for line in p.read_text().splitlines():
        if line.startswith("# entity"):
            header = line
        elif line and not line.startswith("#"):
            s, n = line.split()
            rows.append((int(s, 16), int(n)))
    total = sum(n for _, n in rows)
    known = sum(n for s, n in rows if s in by_size)
    print(header)
    print(f"{len(rows)} distinct sizes, {total} allocations; {known} ({100 * known / max(total, 1):.1f}%) match a decoded class size")
    unknown = [(s, n) for s, n in rows if s not in by_size]
    if unknown:
        print("sizes with NO matching class (non-entity allocations, or a wrong decoded size):")
        for s, n in sorted(unknown, key=lambda x: -x[1])[:15]:
            print(f"  0x{s:X}  x{n}")
    print("most frequent entity sizes:")
    for s, n in sorted(rows, key=lambda x: -x[1])[:15]:
        names = by_size.get(s, ["?"])
        print(f"  0x{s:<5X} x{n:<6} {', '.join(names[:4])}{' ...' if len(names) > 4 else ''}")
    seen = {s for s, _ in rows}
    never = [name for s, names in by_size.items() if s not in seen for name in names]
    print(f"classes whose size was never allocated in this session: {len(never)} of {len(classes)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
