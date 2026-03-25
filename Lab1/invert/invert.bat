@echo off
setlocal EnableDelayedExpansion

set "EXE=invert.exe"
set "PASSED=0"
set "FAILED=0"
set "TOTAL=0"

if not exist "%EXE%" (
    echo Error: %EXE% not found.
    pause
    exit /b 1
)

echo ========================================
echo      TESTING %EXE% PROGRAM
echo ========================================
echo.

REM Helper function to run a test
REM Usage: call :RunTest "TestName" "InputFileContent" "ExpectedOutput"
goto Main

:RunTest
set /a TOTAL+=1
set "T_NAME=%~1"
set "T_INPUT=%~2"
set "T_EXPECT=%~3"

echo [Test !TOTAL!] !T_NAME!

REM Create input file with proper line endings
> test_in.txt (
    for %%L in ("!T_INPUT!") do echo %%~L
)

REM Run program
"%EXE%" test_in.txt > test_out.txt 2>&1

REM Prepare expected output file
> test_exp.txt (
    for %%L in ("!T_EXPECT!") do echo %%~L
)

REM Compare results
fc /w test_out.txt test_exp.txt > nul 2>&1
if !errorlevel! equ 0 (
    echo   Input: Matrix from test_in.txt
    echo   Expected: [PASS]
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: Matrix from test_in.txt
    echo   Expected: !T_EXPECT!
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.
goto :eof

:Main
REM Test 1: Standard Matrix
call :RunTest "Standard Matrix (3x3 invertible)" "1	2	3^
0	1	4^
5	6	0" "-24.000	18.000	5.000^
20.000	-15.000	-4.000^
-5.000	4.000	1.000"

REM Test 2: Non-invertible (singular matrix)
call :RunTest "Non-invertible (determinant = 0)" "1	2	3^
2	4	6^
1	2	3" "Non-invertible"

REM Test 3: Invalid Characters (non-numeric)
call :RunTest "Invalid characters in matrix" "1	2	a^
2	4	6^
1	2	3" "Invalid matrix"

REM Test 4: Wrong Number of Rows
call :RunTest "Wrong number of rows" "1	2	3^
4	5	6" "Invalid matrix format"

REM Test 5: Wrong Number of Columns
call :RunTest "Wrong number of columns" "1	2^
4	5^
7	8" "Invalid matrix format"

REM Test 6: Help Flag
set /a TOTAL+=1
echo [Test !TOTAL!] Help flag (-h)
"%EXE%" -h > test_out.txt 2>&1
findstr "Usage" test_out.txt > nul
if !errorlevel! equ 0 (
    echo   Input: invert.exe -h
    echo   Expected: Help message with Usage information
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: invert.exe -h
    echo   Expected: Help message with Usage information
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Test 7: Too Many Arguments
set /a TOTAL+=1
echo [Test !TOTAL!] Too many arguments
"%EXE%" a.txt b.txt > test_out.txt 2>&1
findstr "ERROR" test_out.txt > nul
if !errorlevel! equ 0 (
    echo   Input: invert.exe a.txt b.txt
    echo   Expected: ERROR message
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: invert.exe a.txt b.txt
    echo   Expected: ERROR message
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Test 8: Non-existent file
set /a TOTAL+=1
echo [Test !TOTAL!] Non-existent file
"%EXE%" nonexistent.txt > test_out.txt 2>&1
findstr "Invalid matrix format" test_out.txt > nul
if !errorlevel! equ 0 (
    echo   Input: invert.exe nonexistent.txt
    echo   Expected: Invalid matrix format message
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: invert.exe nonexistent.txt
    echo   Expected: Invalid matrix format message
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Test 9: Empty file
set /a TOTAL+=1
echo [Test !TOTAL!] Empty file
> empty.txt type nul
"%EXE%" empty.txt > test_out.txt 2>&1
findstr "Invalid matrix format" test_out.txt > nul
if !errorlevel! equ 0 (
    echo   Input: invert.exe empty.txt
    echo   Expected: Invalid matrix format message
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: invert.exe empty.txt
    echo   Expected: Invalid matrix format message
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Cleanup
del test_in.txt test_out.txt test_exp.txt empty.txt 2>nul

echo ========================================
echo      TEST RESULTS SUMMARY
echo ========================================
echo.
echo Total tests: %TOTAL%
echo Passed: %PASSED% [PASS]
echo Failed: %FAILED% [FAIL]
echo.

if %FAILED% equ 0 (
    echo [PASS] ALL TESTS PASSED SUCCESSFULLY!
) else (
    echo [FAIL] ERRORS DETECTED IN %FAILED% TESTS!
)

echo.
pause