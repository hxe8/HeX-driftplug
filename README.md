# HEXDRIFT

```text
    ╔══════════════════════════════════════════════════════════════╗
    ║  deterministic entitlement drift review for internal edges  ║
    ╚══════════════════════════════════════════════════════════════╝
```

**hexdrift** is a compact C++20 engine for reviewing **authorization drift** between two access snapshots.
It is shaped like an internal security service: cold output, deterministic rules, small surface area.

When large systems change fast, access graphs rot quietly. Temporary grants stay. Legacy overrides spread.
This repository models the post-change review pass a larger platform team would run after migrations,
incident escalations, emergency overrides, or IAM sync failures.

## What it solves

It compares:
- a **baseline** snapshot
- a **current** snapshot

Then it isolates newly introduced grants and scores them using deterministic risk factors:
- privileged roles
- sensitive resources
- wildcard scope expansion
- weak grant sources
- service identity spread

That makes it useful for enterprise-style problems such as:
- entitlement drift after infra migration
- emergency access review
- prod access expansion checks
- tenant isolation review
- change-window access audit

## Why the repo looks like this

The point is not a giant codebase.
The point is **shape**.

- clean boundaries
- no framework noise
- deterministic behavior
- explainable output
- strong repo identity

This repo is intentionally small from the outside and dense where it matters.

## Layout

```text
hexdrift-cpp/
├─ include/hexdrift/
│  ├─ engine.hpp
│  ├─ format.hpp
│  ├─ model.hpp
│  ├─ parser.hpp
│  └─ score.hpp
├─ src/
│  ├─ engine.cpp
│  ├─ format.cpp
│  ├─ main.cpp
│  ├─ model.cpp
│  ├─ parser.cpp
│  └─ score.cpp
├─ tests/
│  └─ smoke.cpp
├─ LICENSE
└─ README.md
```

## Build

No makefile. No cmake. Just C++.

### g++
```bash
mkdir -p build
c++ -std=c++20 -O2 -Wall -Wextra -pedantic -Iinclude \
  src/model.cpp src/parser.cpp src/score.cpp src/engine.cpp src/format.cpp src/main.cpp \
  -o build/hexdrift
```

### clang++
```bash
mkdir -p build
clang++ -std=c++20 -O2 -Wall -Wextra -pedantic -Iinclude \
  src/model.cpp src/parser.cpp src/score.cpp src/engine.cpp src/format.cpp src/main.cpp \
  -o build/hexdrift
```

## Test

```bash
c++ -std=c++20 -O2 -Wall -Wextra -pedantic -Iinclude \
  src/model.cpp src/parser.cpp src/score.cpp src/engine.cpp src/format.cpp tests/smoke.cpp \
  -o build/hexdrift-smoke && ./build/hexdrift-smoke
```

## Input format

Each line is one grant:

```text
user|tenant|resource|role|source|granted_at
```

Example baseline:

```text
alice|tenant-a|dev/api|reader|iam-sync|2026-01-01
svc-billing|tenant-a|prod/billing|reader|iam-sync|2026-01-01
```

Example current:

```text
alice|tenant-a|dev/api|reader|iam-sync|2026-01-01
svc-billing|tenant-a|prod/billing|reader|iam-sync|2026-01-01
svc-billing|tenant-a|prod/payment*|prod-admin|manual-override|2026-02-09
```

## Run

```bash
./build/hexdrift scan --baseline baseline.hxd --current current.hxd
./build/hexdrift scan --baseline baseline.hxd --current current.hxd --json
./build/hexdrift scan --baseline baseline.hxd --current current.hxd --threshold 70
```

## Example output

```text
hexdrift :: entitlement drift review
-------------------------------------
baseline grants : 2
current grants  : 3
new grants      : 1
flagged grants  : 1

[ 98] critical  tenant-a :: svc-billing -> prod-admin @ prod/payment*
      source: manual-override | granted_at: 2026-02-09
      reasons: privileged-role, sensitive-resource, weak-source, wildcard-scope, service-identity
```

## Notes

- deterministic scoring only
- no external dependencies
- no hidden runtime behavior
- built as an internal-style review primitive

## Contact

**Hex**  
Discord: **hxe8**

## License

MIT
