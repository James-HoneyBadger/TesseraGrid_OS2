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

## Acer native qualification — 2026-12-26

- Transferred original VDI to Acer external SSD; base is mode 0400.
  SHA-256 verified again after guest repair:
  6719c2c46b0dfaf266c65e6778181ecf3c179ee2c849647cc9d288a0cdb7849a.
  VDI image check passed; MBR 55aa, active type 07 at LBA 63,
  41929587 sectors, three unused entries. Guest reports C: HPFS.
  All writes are to warp-working.qcow2. No original changes.
- KVM with Pentium III/no APIC, no ACPI/HPET, 128 MiB, one CPU and no
  network booted Warp 4.52 to Workplace Shell after old driver warnings.
- Open Watcom build passed, native LX PM TESSERA.EXE and LX console TGTEST.EXE.
  Guest executed TGTEST.EXE: all modes, determinism, sessions, Wireworld
  migration, entropy, history and auxiliary-state checks passed.
  Single/two-worker equivalence fixture passed; actual OS/2 worker is serial.
- Native PM launch, glider, step (gen 1), run/pause (gen 18), clear (gen 0,
  cells 0), save/open (restored gen 18, cells 5) and orderly exit PASSED.
  Evidence: vm/test-result.png, tessera-start.png, step.png, paused.png,
  cleared.png, restored.png and after-exit.png.
- Guest repair succeeded: commented five incompatible device lines and
  renamed obsolete VirtualBox/network STARTUP.CMD. Backups CONFIG.ORI and
  STARTUP.ORI in C:\TGQA; original VDI untouched. Reboot verification pending.
- Launch helper vm/start-warp.sh refuses duplicate VM startup; syntax checked.
- Remaining: clean restart, menu/pattern/boundary/grid/mouse qualification,
  endurance, UI review and packaging. No release authorized while any gate
  is open. Native PM port currently excludes custom-rule editing,
  analysis/history UI, and RLE import.

### Post-repair boot and UI
- Reboot via guest Ctrl-Alt-Del, reached WPS unattended in about 3 minutes.
  No former driver prompt or network requester prompt observed. HPFS
  mounted, command window and pointer responsive. Guest remains offline;
  unsupported audio devices also disabled.
- Repeated TGTEST.EXE after reboot: passed. TESSERA.EXE launched from HPFS.
  Mouse click increased population from 5 to 6; Wireworld mode, 128x128
  grid, circuit pattern (32 occupied cells), Dead boundary selection,
  randomization (4096 occupied cells), Fast and Run controls exercised.
  Running generation increased from 22 to 112.
- A 30-minute screenshot/status collector is running under
  vm/endurance-20261226; this is IN PROGRESS, not a PASS. Endurance,
  remaining UI checks and packaging are still release blockers.

## Expanded native feature candidate — 2026-12-26 (UNRELEASED)

- Separate candidate tree and VM overlay; current original VM endurance
  continues. No modification to original VDI or previous application.
- Added native rule editor, binary RLE import (transactional), history
  back/forward and optional population graph, metrics/entropy/cycle
  dialog, 256 and 512 grids, unique Randomize mnemonic, and memory
  bitmap painting (fallback to direct rendering if allocation fails).
- Both host regression programs compiled with warnings-as-errors and
  AddressSanitizer/UndefinedBehaviorSanitizer and passed; leak detection
  enabled. Open Watcom cross-build produced all three native LX programs.
- VM candidate boot/guest execution/GUI validation/packaging/new endurance
  remain pending. Original VM endurance at sample 10: generation 5548,
  4096 occupied cells, 128x128, running. No release.
- Private ISO extracted and all manifest hashes matched; private ZIP
  CRC check passed. Identical hash-verified copies stored on Studio external
  HBU volume. No release tag, push or publication.
- Original baseline reached sample 15, generation 8077 at 11:08:26,
  with unchanged 4096 occupied Wireworld cells.
- Initial independent pristine candidate overlay encountered a QEMU/KVM
  special-register error (internal-error status); preserved its boot log.
  Recovery used QMP live drive-backup sync=top to a new QCOW2 backed by
  the original read-only base. Backup job concluded 6422528/6422528
  bytes without error, qemu-img check passed, original VM stayed running.
  Repaired clone is independently booting; guest results still pending.
- Supplemental ASan/UBSan RLE parser fuzz: explicit 512x512 edge fixture
  plus 5000 deterministic random/malformed inputs; 1 accepted, 4999
  rejected, all rejections preserved the existing grid. All checks passed.
  Host-only rle_fuzz.c retained for repeat testing.
- Repaired clone successfully completed HPFS CHKDSK and started WPS.
  Guest QA.CMD executed TGTEST.EXE and TGFEAT.EXE: both PASSED on native
  32-bit Warp 4.52; screenshot candidate-vm/native-regression.png.
- Native GUI: custom B36/S23 accepted and verified through metrics;
  invalid B9/S23 rejected; four-state Generations applied; step/undo/redo
  restored generations 1/2; population graph displayed; standard glider
  RLE imported as 5 cells, malformed RLE rejected without altering it;
  Elementary rule 90 saved, cleared and restored at generation 2,
  population 5. All observed in PM screenshots.
- Found 512x512 layout overlap in default window. Fixed automatic
  maximize for large grids, footer repaint and footer click exclusion,
  15 distinct state colors, centered rules dialog. Rebuilt successfully.
  Final TESSERA.EXE SHA256:
  06245b45428cf122152b32c987193d1b913d75c777d1ecae276fe08a4921a696.
  TGTEST and TGFEAT binaries unchanged (identical SHA256).
  Verified 512x512 auto-maximize, unobscured chart/status, single step,
  centered native rule dialog, 256x256 randomization and fast run.
- Final candidate running 256x256 Conway Life with rolling 100-snapshot
  history and graphical chart; 30-minute collector started 11:21:52 CST
  in candidate-vm/endurance-layout-fixed. Original baseline still
  running independently, sample 28 gen 14378. No automatic release.
- Original fallback continuation canceled before it touched the baseline.
  Remaining: review completed candidate endurance evidence, pause/exit
  and relaunch after endurance, final smoke and release gate review.

### Baseline endurance conclusion
- PASS: all 31 samples captured from 10:53:23 to 11:23:34 CST,
  128x128 Wireworld, 4096 occupied cells. Final sampled generation
  15407; Pause accepted at generation 15589, confirming responsiveness.
  VM left running with simulation paused. Evidence sample-30.png and
  endurance-complete-paused.png. Base VDI mode 0400 and SHA256 unchanged
  after both VM activities (6719c2c46b0dfaf266c65e6778181ecf3c179ee2c849647cc9d288a0cdb7849a).
- Expanded final candidate sample 1: generation 467, history 100/100,
  256x256 and 2913 occupied cells; host RSS 183860 KiB unchanged
  from sample 0. New 30-minute collector remains RUNNING; not marked PASS.
  Final revised QA ISO and ZIP extracted checksums and CRC passed.
  Guest review after complete, final smoke and publication gate pending.
