@echo off
rem Copy built plugin DLL to tSIP build output directories (modules subdirectory):
rem Debug_Build and Release_Build.
rem Used by g729.cbp (post-build step).
rem
rem Usage: copy_to_tsip.bat path\to\g729.dll
rem tSIP application directory can be overridden with TSIP_DIR environment
rem variable, default: ..\tSIP\tSIP (relative to this script).

setlocal

set DLL=%~1
if "%DLL%"=="" (
	echo ERROR: DLL path not specified
	exit /b 1
)
set DLL=%DLL:/=\%
if not exist "%DLL%" (
	echo ERROR: "%DLL%" not found
	exit /b 1
)
if "%TSIP_DIR%"=="" set TSIP_DIR=%~dp0..\tSIP\tSIP

set COPYFAILED=0
for %%B in (Debug_Build Release_Build) do (
	if exist "%TSIP_DIR%\%%B" (
		if not exist "%TSIP_DIR%\%%B\modules" mkdir "%TSIP_DIR%\%%B\modules"
		copy /y "%DLL%" "%TSIP_DIR%\%%B\modules\g729.dll" >nul
		if errorlevel 1 (
			echo ERROR: failed to copy to %TSIP_DIR%\%%B\modules - is tSIP running?
			set COPYFAILED=1
		) else (
			echo Updated %TSIP_DIR%\%%B\modules\g729.dll
		)
	) else (
		echo Skipped %TSIP_DIR%\%%B - directory not found
	)
)
exit /b %COPYFAILED%
