# Initial qualification — 2026-12-26

- Existing Windows 2000 portable C engine copied with MIT license and provenance.
- macOS host test: all modes, determinism, sessions, Wireworld migration,
  entropy, history and auxiliary state checks passed.
- Open Watcom v2 2026-12-05 Linux x64 cross-compiler: main.c and classic.c
  compiled to object files with OS/2 target. Initial link failed because the
  Linux compiler generated .o names. Build script now sets explicit .obj names.
- Link re-run and resource compilation pending. Docker filesystem became
  read-only when the Mac Studio internal SSD reported only 116 MiB free.
- OS/2 Warp 4.52 VDI passed qemu-img check. Boot reaches the Warp splash,
  diagnostic boot identifies CLOCK01.SYS load failure. CPU/timer and VGA
  compatibility experiments did not reach Workplace Shell. Snapshot-only
  tests preserve the VDI; the test VM has been stopped.
- Native guest runtime, file dialogs, PM painting, menu operation, mouse
  editing, timers and target-hardware compatibility remain unverified.
- No release or publication.
