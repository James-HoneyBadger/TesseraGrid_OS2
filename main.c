/* SPDX-License-Identifier: MIT */
#define INCL_WIN
#define INCL_GPI
#include <os2.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "classic.h"
#include "ids.h"

#define TIMER_ID 1
#define STATUS_HEIGHT 25
static HAB hab;
static HWND frame;
static Grid grid;
static BOOL running;
static ULONG delay = 160;
static LONG cell, left, bottom;
static const LONG colors[] = {
    0xF5F3EA, 0x517A56, 0x577D9C, 0xB78249, 0x996A95,
    0xAB5959, 0x649B93, 0xA8A15F
};

static void layout(HWND hwnd) {
    RECTL r;
    LONG cx, cy;
    WinQueryWindowRect(hwnd, &r);
    cx = (r.xRight - r.xLeft) / (LONG)grid.w;
    cy = (r.yTop - r.yBottom - STATUS_HEIGHT) / (LONG)grid.h;
    cell = cx < cy ? cx : cy;
    if (cell < 1) cell = 1;
    left = (r.xRight - (LONG)grid.w * cell) / 2;
    bottom = STATUS_HEIGHT + (r.yTop - STATUS_HEIGHT - (LONG)grid.h * cell) / 2;
}
static void refresh(HWND hwnd) {
    char title[96];
    sprintf(title, "TesseraGrid/OS2 - %s%s", mode_names[grid.mode],
            running ? " (running)" : " (paused)");
    WinSetWindowText(frame, title);
    WinInvalidateRect(hwnd, NULL, FALSE);
}
static void stop(HWND hwnd) {
    if (running) WinStopTimer(hab, hwnd, TIMER_ID);
    running = FALSE;
}
static void toggle(HWND hwnd) {
    if (running) stop(hwnd);
    else running = WinStartTimer(hab, hwnd, TIMER_ID, delay) != 0;
}
static void message(HWND hwnd, const char *text) {
    WinMessageBox(HWND_DESKTOP, hwnd, (PSZ)text, "TesseraGrid/OS2", 0,
                  MB_OK | MB_INFORMATION | MB_MOVEABLE);
}
static void session(HWND hwnd, BOOL save) {
    FILEDLG dlg;
    HWND selected;
    FILE *test;
    stop(hwnd);
    memset(&dlg, 0, sizeof(dlg));
    dlg.cbSize = sizeof(dlg);
    dlg.fl = FDS_CENTER | (save ? FDS_SAVEAS_DIALOG : FDS_OPEN_DIALOG);
    strcpy(dlg.szFullFile, "*.TGC");
    selected = WinFileDlg(HWND_DESKTOP, hwnd, &dlg);
    if (selected && dlg.lReturn == DID_OK) {
        if (save) {
            test = fopen(dlg.szFullFile, "rb");
            if (test) {
                fclose(test);
                if (WinMessageBox(HWND_DESKTOP, hwnd, "Replace existing file?",
                        "Save session", 0, MB_YESNO | MB_QUERY | MB_MOVEABLE) != MBID_YES)
                    return;
            }
            if (!save_grid(&grid, dlg.szFullFile)) message(hwnd, "Unable to save session.");
        } else if (!load_grid(&grid, dlg.szFullFile)) {
            message(hwnd, "Invalid or unreadable TesseraGrid session.");
        }
    }
    refresh(hwnd);
}
static void paint(HWND hwnd) {
    HPS ps;
    RECTL r, rect;
    POINTL point;
    unsigned x, y, state;
    char status[128];
    ps = WinBeginPaint(hwnd, NULLHANDLE, &r);
    GpiCreateLogColorTable(ps, 0, LCOLF_RGB, 0, 0, NULL);
    WinQueryWindowRect(hwnd, &rect);
    WinFillRect(ps, &rect, 0xE6E6DC);
    layout(hwnd);
    rect.xLeft = left;
    rect.xRight = left + (LONG)grid.w * cell;
    rect.yBottom = bottom;
    rect.yTop = bottom + (LONG)grid.h * cell;
    WinFillRect(ps, &rect, colors[0]);
    for (y = 0; y < grid.h; ++y) {
        for (x = 0; x < grid.w; ++x) {
            state = grid.cells[y * grid.w + x];
            if (!state) continue;
            rect.xLeft = left + (LONG)x * cell;
            rect.xRight = rect.xLeft + cell - (cell > 4);
            rect.yBottom = bottom + (LONG)(grid.h - 1 - y) * cell;
            rect.yTop = rect.yBottom + cell - (cell > 4);
            WinFillRect(ps, &rect, colors[1 + (state - 1) % 7]);
        }
    }
    if (grid.mode == ANT) {
        rect.xLeft = left + (LONG)grid.ax * cell;
        rect.xRight = rect.xLeft + cell;
        rect.yBottom = bottom + (LONG)(grid.h - 1 - grid.ay) * cell;
        rect.yTop = rect.yBottom + cell;
        WinFillRect(ps, &rect, 0xC04949);
    }
    sprintf(status, "Gen: %lu   Cells: %lu   %ux%u   %s",
            grid.gen, grid.pop, grid.w, grid.h, running ? "Running" : "Paused");
    point.x = 8; point.y = 7;
    GpiSetColor(ps, 0x23372B);
    GpiCharStringAt(ps, &point, (LONG)strlen(status), status);
    WinEndPaint(ps);
}
static MRESULT EXPENTRY client(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2) {
    unsigned id;
    LONG x, y;
    unsigned long idx;
    switch (msg) {
    case WM_PAINT:
        paint(hwnd);
        return 0;
    case WM_SIZE:
        WinInvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_BUTTON1DOWN:
        layout(hwnd);
        x = (LONG)SHORT1FROMMP(mp1) - left;
        y = (LONG)SHORT2FROMMP(mp1) - bottom;
        if (x >= 0 && y >= 0 && x < (LONG)grid.w * cell && y < (LONG)grid.h * cell) {
            stop(hwnd);
            idx = (unsigned long)(grid.h - 1 - y / cell) * grid.w + x / cell;
            grid.cells[idx] = (unsigned char)((grid.cells[idx] + 1) % (maxstate(&grid) + 1));
            recount(&grid);
            refresh(hwnd);
        }
        return 0;
    case WM_TIMER:
        if (SHORT1FROMMP(mp1) == TIMER_ID && running) {
            step(&grid);
            WinInvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    case WM_COMMAND:
        id = SHORT1FROMMP(mp1);
        if (id >= ID_MODE && id < ID_MODE + MODES) {
            stop(hwnd); reset(&grid, id - ID_MODE, grid.w, grid.h); pattern(&grid, 0);
        } else if (id >= ID_PATTERN && id < ID_PATTERN + 5) {
            stop(hwnd); pattern(&grid, id - ID_PATTERN);
        } else if (id >= ID_BOUNDARY && id < ID_BOUNDARY + 3) {
            stop(hwnd); grid.boundary = id - ID_BOUNDARY;
        } else if (id >= ID_SIZE && id < ID_SIZE + 3) {
            unsigned n = id == ID_SIZE ? 32 : id == ID_SIZE + 1 ? 64 : 128;
            stop(hwnd); reset(&grid, grid.mode, n, n); pattern(&grid, 0);
        } else switch (id) {
        case ID_RUN: toggle(hwnd); break;
        case ID_STEP: stop(hwnd); step(&grid); break;
        case ID_CLEAR: stop(hwnd); clear(&grid); break;
        case ID_RANDOM: stop(hwnd); randomize(&grid, (unsigned long)time(NULL), 25); break;
        case ID_OPEN: session(hwnd, FALSE); break;
        case ID_SAVE: session(hwnd, TRUE); break;
        case ID_FAST: stop(hwnd); delay = 80; break;
        case ID_SLOW: stop(hwnd); delay = 300; break;
        case ID_ABOUT:
            message(hwnd, "TesseraGrid/OS2\r\nNative 32-bit Presentation Manager edition.\r\n"
                     "MIT-licensed TesseraGrid engine.\r\nHoney Badger Universe LLC.");
            break;
        case ID_EXIT:
            WinPostMsg(hwnd, WM_CLOSE, 0, 0);
            return 0;
        }
        refresh(hwnd);
        return 0;
    case WM_CLOSE:
        stop(hwnd);
        WinPostMsg(hwnd, WM_QUIT, 0, 0);
        return 0;
    }
    return WinDefWindowProc(hwnd, msg, mp1, mp2);
}
int main(void) {
    HMQ queue;
    HWND hwnd;
    QMSG msg;
    ULONG flags = FCF_TITLEBAR | FCF_SYSMENU | FCF_SIZEBORDER | FCF_MINMAX |
                 FCF_MENU | FCF_TASKLIST | FCF_CLOSEBUTTON;
    LONG width, height;
    hab = WinInitialize(0);
    if (!hab) return 1;
    queue = WinCreateMsgQueue(hab, 0);
    if (!queue) { WinTerminate(hab); return 1; }
    reset(&grid, LIFE, 64, 64);
    pattern(&grid, 0);
    if (!WinRegisterClass(hab, "TesseraGridOS2", client, CS_SIZEREDRAW, 0)) goto fail;
    frame = WinCreateStdWindow(HWND_DESKTOP, 0, &flags, "TesseraGridOS2",
                              "TesseraGrid/OS2", 0, NULLHANDLE, ID_MAIN, &hwnd);
    if (!frame) goto fail;
    width = WinQuerySysValue(HWND_DESKTOP, SV_CXSCREEN);
    height = WinQuerySysValue(HWND_DESKTOP, SV_CYSCREEN);
    if (width > 720) width = 720;
    if (height > 560) height = 560;
    WinSetWindowPos(frame, HWND_TOP, 8, 8, width - 32, height - 60,
                    SWP_SIZE | SWP_MOVE | SWP_SHOW | SWP_ACTIVATE);
    refresh(hwnd);
    while (WinGetMsg(hab, &msg, NULLHANDLE, 0, 0)) WinDispatchMsg(hab, &msg);
    WinDestroyWindow(frame);
    WinDestroyMsgQueue(queue);
    WinTerminate(hab);
    return 0;
fail:
    WinDestroyMsgQueue(queue);
    WinTerminate(hab);
    return 1;
}
