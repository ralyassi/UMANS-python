SETLOCAL ENABLEDELAYEDEXPANSION

:: policies
FOR %%P IN (Dutra Karamouzas Moussaid ORCA PLEdestrians PowerLaw RVO SocialForces) DO (

	:: scenarios
	FOR %%S IN (Circle5 Circle10 Circle15 Circle25 Circle50 1to1-90Degrees 1to1-135Degrees 1to1-180Degrees 1to10-45Degrees 1to10-90Degrees 1to10-180Degrees 25to25-90Degrees 25to25-180Degrees) DO (
	
		SET outputFolder=%cd%\output\%%S\%%P
		SET scenarioFile=examples/%%S-%%P.xml
		
		if not exist "!outputFolder!" mkdir "!outputFolder!"
	
		"build/Release/UMANS_ConsoleApplication_Windows.exe" -i "!scenarioFile!" -o "!outputFolder!" -t 4
	)
)

pause
