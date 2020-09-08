:: Batch file for creating a stand-alone release of the UMANS binaries.
:: Created by Wouter van Toll on April 28, 2020.

@ECHO OFF

SETLOCAL ENABLEDELAYEDEXPANSION

set version=1.0.1

set RootFolder=C:\Users\wvantoll\Documents\Code
set UMANSFolder=%RootFolder%\UMANS
set UMANSBuildFolder=%UMANSFolder%\build\Release
set TargetFolder=%RootFolder%\UMANS-v%version%-win
set TargetFolderLicenses=%TargetFolder%\3rd-party-licenses
set TargetFolderBinaries=%TargetFolder%\bin

cd "%UMANSFolder%"

:: create main output folder
echo Creating target directory %TargetFolder%...
mkdir "%TargetFolder%"

:: copy readme files
echo Copying readme files...
for %%F in (AUTHORS.md README.md COPYING) do (
	copy "%UMANSFolder%\%%F" "%TargetFolder%\%%F"
)

:: copy examples
echo Copying example files...
robocopy "%UMANSFolder%\examples" "%TargetFolder%\examples" /e /copyall /NFL /NDL /NJH /NJS /nc /ns /np

:: copy licenses
echo Copying license files...
mkdir "%TargetFolderLicenses%"
for %%F in (earcut nanoflann ORCA tinyxml) do (
	copy "%UMANSFolder%\src\3rd-party\%%F\LICENSE-%%F" "%TargetFolderLicenses%\LICENSE-%%F"
)

:: do a full Windows deploy of the Qt GUI application
echo Deploying Qt application...
cd C:\Qt\5.12.0\msvc2017_64\bin
windeployqt "%UMANSBuildFolder%\UMANS-GUI.exe"

:: copy the bin folder
echo Copying binaries and Qt files...
mkdir "%TargetFolderBinaries%"
robocopy "%UMANSBuildFolder%" "%TargetFolderBinaries%" /e /copyall /xf *.lib *.exp /NFL /NDL /NJH /NJS /nc /ns /np

:: create a ZIP file
echo Creating zip file...
cd "%UMANSFolder%"
7z a "%TargetFolder%.zip" "%TargetFolder%" -mx9 

pause
