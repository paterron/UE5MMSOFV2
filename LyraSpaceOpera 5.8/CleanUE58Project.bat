@echo off
setlocal enabledelayedexpansion
chcp 65001 >nul

echo ========================================================
echo   UE 5.8 C++ / Visual Studio Temp Cleaner
echo ========================================================
echo Arbeitsverzeichnis: "%~dp0"
echo.

REM Wechsel in den Ordner, in dem die .bat-Datei liegt
cd /d "%~dp0"

REM Pruefen, ob eine .uproject-Datei vorhanden ist
set "UPROJECT="
for %%F in (*.uproject) do (
    set "UPROJECT=%%~fF"
    goto :found_uproject
)

:found_uproject
if not defined UPROJECT (
    echo [FEHLER] Keine .uproject-Datei im aktuellen Ordner gefunden!
    echo Bitte lege diese .bat-Datei in den Hauptordner deines UE-Projekts.
    pause
    exit /b 1
)

echo Gefundenes Projekt: "%UPROJECT%"
echo.
echo Folgende Ordner und Dateien werden geloescht:
echo  - Binaries, Intermediate, Saved, DerivedDataCache
echo  - .vs, .idea, *.sln, *.vcxproj*, *.suo, *.user, *.db, *.opendb, *.VC.db
echo  - Gleiche Build-/Temp-Ordner in allen Unterordnern von Plugins\
echo.
choice /C JN /M "Fortfahren und loeschen? (J=Ja, N=Nein)"
if errorlevel 2 (
    echo Abgebrochen.
    pause
    exit /b 0
)

echo.
echo [1/4] Loesche Projekt-Build- und Cache-Ordner...
for %%D in ("Binaries" "Intermediate" "Saved" "DerivedDataCache" ".vs" ".idea") do (
    if exist "%%~D" (
        echo   Entferne Ordner: %%~D
        rmdir /s /q "%%~D"
    )
)

echo [2/4] Loesche Plugin-Build- und Temp-Ordner (Plugins\*)...
if exist "Plugins" (
    for /d %%P in ("Plugins\*") do (
        for %%D in ("Binaries" "Intermediate" "DerivedDataCache" ".vs") do (
            if exist "%%~fP\%%~D" (
                echo   Entferne Plugin-Ordner: %%~P\%%~D
                rmdir /s /q "%%~fP\%%~D"
            )
        )
    )
)

echo [3/4] Loesche Visual-Studio-Projekt- und Temp-Dateien...
for %%G in ("*.sln" "*.vcxproj" "*.vcxproj.filters" "*.vcxproj.user" "*.suo" "*.user" "*.db" "*.opendb" "*.VC.db" "*.VC.VC.opendb") do (
    del /f /q "%%~G" 2>nul
)

REM Optional: Auch in Plugins\* nach ueberfluessigen .vcxproj/.user/.db suchen
if exist "Plugins" (
    for /r "Plugins" %%F in ("*.vcxproj" "*.vcxproj.filters" "*.vcxproj.user" "*.suo" "*.user" "*.db" "*.opendb" "*.VC.db") do (
        del /f /q "%%~fF" 2>nul
    )
)

echo [4/4] Loesche UE-eigene Temp-/Log-/Objekt-Reste...
for /r "." %%F in ("*.pdb" "*.ilk" "*.obj" "*.pch" "*.tlog" "*.lastbuildstate") do (
    REM Nur ausserhalb von Source-Ordnern loeschen (Sicherheitscheck)
    echo "%%~fF" | findstr /i /c:"\Source\" >nul
    if errorlevel 1 (
        del /f /q "%%~fF" 2>nul
    )
)

echo.
echo Aufraeumen abgeschlossen!
choice /C JN /M "Visual-Studio-Projektdateien (.sln / .vcxproj) jetzt neu generieren? (J=Ja, N=Nein)"
if errorlevel 2 (
    echo Fertig. Beim naechsten Oeffnen der .uproject-Datei baut UE 5.8 die Module neu.
    pause
    exit /b 0
)

REM UnrealVersionSelector nutzen, um Projektdateien neu zu generieren
set "UVS=%CommonProgramFiles%\Unreal Engine\Utilities\UnrealVersionSelector\UnrealVersionSelector.exe"
if not exist "%UVS%" (
    set "UVS=%ProgramFiles(x86)%\Epic Games\Launcher\Engine\Binaries\Win64\UnrealVersionSelector.exe"
)

if exist "%UVS%" (
    echo Generiere Visual-Studio-Projektdateien neu...
    "%UVS%" /projectfiles "%UPROJECT%"
    echo Projektdateien wurden neu erstellt.
) else (
    echo [HINWEIS] UnrealVersionSelector.exe wurde an den Standardpfaden nicht gefunden.
    echo Klicke rechts auf "%UPROJECT%" und waehle "Generate Visual Studio project files".
)

echo.
echo Fertig!
pause
exit /b 0