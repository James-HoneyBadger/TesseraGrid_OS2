#!/bin/sh
set -eu
: "${WATCOM:?Set WATCOM to the Open Watcom toolchain directory}"
export PATH="$WATCOM/binl64:$WATCOM/binl:$PATH"
export INCLUDE="$WATCOM/h:$WATCOM/h/os2"
wcc386 -bt=os2 -4r -ox -w4 -zq -fo=main.obj main.c
wcc386 -bt=os2 -4r -ox -w4 -zq -fo=classic.obj classic.c
wlink system os2v2_pm option quiet name TESSERA.EXE file main.obj,classic.obj
wrc -q -bt=os2 -i="$WATCOM/h/os2" tessera.rc TESSERA.EXE
