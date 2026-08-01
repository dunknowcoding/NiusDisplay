@echo off
REM ---------------------------------------------------------------------------
REM NiusDisplay 8051 (IAR) - archive shim.
REM
REM Copyright 2026 dunknowcoding (NiusRobotLab)
REM SPDX-License-Identifier: Apache-2.0
REM
REM WHY THIS EXISTS
REM
REM The Arduino builder invokes recipe.ar.pattern ONCE PER OBJECT, and relies
REM on the archiver appending. GNU ar with "rcs" does. IAR's xar does NOT: it
REM REBUILDS the library from the objects it is given, so each call discards
REM everything the previous one put there.
REM
REM Measured rather than assumed -- an archive holding one object was 54383
REM bytes, and after "adding" a second it was 13670. Only the last object
REM survives.
REM
REM The failure that produces is thoroughly misleading. The link reports
REM undefined symbols for methods that plainly exist and plainly compiled:
REM
REM   Error[e46]: Undefined external "Print::write(char const *)"
REM
REM which reads as a missing source file or a name-mangling problem, not as an
REM archiver semantics difference.
REM
REM This shim keeps a list file alongside the archive, appends each new object
REM to it (skipping duplicates so incremental builds do not double up), and
REM rebuilds the archive from the whole list every time.
REM
REM Usage:  nius_xar.bat <xar.exe> <archive> <object>
REM ---------------------------------------------------------------------------

setlocal enabledelayedexpansion

set "XAR=%~1"
set "ARCHIVE=%~2"
set "OBJECT=%~3"
set "LIST=%~2.objects"

REM Append unless already present. An incremental rebuild re-archives the same
REM object, and handing xlink two copies gives "module already defined".
if exist "%LIST%" (
  findstr /x /c:"%OBJECT%" "%LIST%" >nul 2>&1
  if errorlevel 1 echo %OBJECT%>>"%LIST%"
) else (
  echo %OBJECT%>"%LIST%"
)

REM Rebuild from the full list.
set "OBJS="
for /f "usebackq delims=" %%f in ("%LIST%") do set OBJS=!OBJS! "%%f"

"%XAR%" "%ARCHIVE%" !OBJS!
exit /b %errorlevel%
