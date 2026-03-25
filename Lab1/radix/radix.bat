@echo off
setlocal enabledelayedexpansion

echo ========================================
echo      TESTING RADIX.EXE PROGRAM
echo ========================================
echo.

set total=0
set passed=0
set failed=0

:: Function to run test and check result
call :runTest "16 10 1F" "31" "Hexadecimal 1F to decimal"
call :runTest "10 2 -5" "-101" "Decimal -5 to binary"
call :runTest "2 16 1111" "15" "Binary 1111 to hexadecimal"
call :runTest "10 10 0" "0" "Zero in decimal system"
call :runTest "10 16 -2147483648" "-80000000" "Minimum negative 32-bit number"
call :runTest "36 10 Z" "35" "Maximum digit in base-36 system"
call :runTest "10 36 35" "Z" "Number 35 in base-36 system"

echo.
echo ========================================
echo      TESTING ERROR CASES
echo ========================================
echo.

call :runErrorTest "1 10 5" "invalid source notation" "Base less than 2"
call :runErrorTest "10 37 A" "invalid destination notation" "Base greater than 36"
call :runErrorTest "10 10 XYZ" "invalid input value or overflow" "Invalid characters"
call :runErrorTest "16 10 G" "invalid input value or overflow" "Digit G in base-16 system"
call :runErrorTest "" "Usage: radix.exe" "Insufficient arguments"

echo.
echo ========================================
echo      TEST RESULTS SUMMARY
echo ========================================
echo.
echo Total tests: %total%
echo Passed: %passed% [PASS]
echo Failed: %failed% [FAIL]
echo.

if %failed% equ 0 (
    echo [PASS] ALL TESTS PASSED SUCCESSFULLY!
) else (
    echo [FAIL] ERRORS DETECTED IN %failed% TESTS!
)

echo.
pause
exit /b 0

:runTest
set /a total+=1
set "params=%~1"
set "expected=%~2"
set "description=%~3"

echo [Test %total%] %description%
echo   Input: radix.exe %params%
echo   Expected: %expected%

for /f "tokens=*" %%a in ('radix.exe %params% 2^>^&1') do set "output=%%a"

if "%output%"=="%expected%" (
    echo   Result: %output% [PASS]
    set /a passed+=1
) else (
    echo   Result: %output% [FAIL]
    echo   Expected: %expected%
    set /a failed+=1
)
echo.
exit /b 0

:runErrorTest
set /a total+=1
set "params=%~1"
set "expected_error=%~2"
set "description=%~3"

echo [Test %total%] %description% (expecting error)
if "%params%"=="" (
    echo   Input: radix.exe (no arguments)
) else (
    echo   Input: radix.exe %params%
)

for /f "tokens=*" %%a in ('radix.exe %params% 2^>^&1') do set "output=%%a"

echo %output% | findstr /i "%expected_error%" >nul

if %errorlevel% equ 0 (
    echo   Result: %output% [PASS] (error detected)
    set /a passed+=1
) else (
    echo   Result: %output% [FAIL] (expected error)
    echo   Expected message containing: %expected_error%
    set /a failed+=1
)
echo.
exit /b 0