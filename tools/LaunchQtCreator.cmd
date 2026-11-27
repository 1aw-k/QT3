@echo off
setlocal

set "SOURCE=%~dp0.."
for %%I in ("%SOURCE%") do set "SOURCE=%%~fI"

set "WORKROOT=%USERPROFILE%\QtWork"
set "LINK=%WORKROOT%\QT3"
set "BUILDWRAP=%WORKROOT%\QT3Build"
set "PROFILE=%SOURCE%\tools\HospitalManager.pro"
set "QTCREATOR=D:\Qt\Tools\QtCreator\bin\qtcreator.exe"

if not exist "%WORKROOT%" mkdir "%WORKROOT%"
if not exist "%LINK%\" mklink /J "%LINK%" "%SOURCE%" >nul
if not exist "%BUILDWRAP%" mkdir "%BUILDWRAP%"
copy /Y "%PROFILE%" "%BUILDWRAP%\HospitalManager.pro" >nul

if not exist "%QTCREATOR%" (
    echo Qt Creator was not found at %QTCREATOR%
    pause
    exit /b 1
)

start "" "%QTCREATOR%" "%BUILDWRAP%\HospitalManager.pro"
