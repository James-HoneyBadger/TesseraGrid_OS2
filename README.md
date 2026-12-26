# TesseraGrid/OS2

Native 32-bit Presentation Manager port of TesseraGrid for OS/2 Warp.
Uses the MIT-licensed classic engine from TesseraGrid Windows 2000
(upstream revision 276fac8320f436641828655532f5dcc84b56cf65).
The original copyright and MIT license are retained.

Build on Linux with Open Watcom v2: set WATCOM and run ./build.sh.
Copy TESSERA.EXE to OS/2 and launch it from the Workplace Shell.
Use the menus to select automata, patterns, grid size, boundary and
simulation controls. Click a cell to cycle its state; this pauses execution.
Open and save compatible TGC session files.

Initial scope: eleven automata and built-in patterns, native file dialogs,
fixed grid sizes, status display, timer-driven simulation. Custom rule
editing, analysis/history UI and RLE import are not yet implemented.
See the original engine tests for headless behavior.
No release until native OS/2 build and runtime testing are complete.
