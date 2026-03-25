@echo off
chcp 65001 > nul
setlocal enabledelayedexpansion

set "EXE=fill.exe"
set "PASSED=0"
set "FAILED=0"
set "TOTAL=0"

echo ========================================
echo      TESTING %EXE% PROGRAM
echo ========================================
echo.

REM Check if fill.exe exists
if not exist "%EXE%" (
    echo ERROR: %EXE% not found!
    echo Please compile the program first
    pause
    exit /b 1
)

REM Create temporary directory for tests
set "temp_dir=%temp%\fill_test_%random%"
mkdir "%temp_dir%" 2>nul

echo Creating test files...
echo.

REM =================================
REM TEST 1: Simple flood fill
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Simple flood fill
echo --------------------------------
set "test1=%temp_dir%\test1.txt"
(
echo ########
echo #......#
echo #.O....#
echo #......#
echo ########
) > "%test1%"

echo Input file:
type "%test1%"
echo.
echo Result:
fill.exe "%test1%" "%temp_dir%\out1.txt" > "%temp_dir%\output1.txt" 2>&1
type "%temp_dir%\out1.txt"

REM Check if fill was performed (O should be replaced)
findstr "O" "%temp_dir%\out1.txt" > nul
if !errorlevel! neq 0 (
    echo   [PASS] Flood fill performed correctly
    set /a PASSED+=1
) else (
    echo   [FAIL] Flood fill not performed
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 2: Multiple areas
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Multiple areas
echo -----------------------------
set "test2=%temp_dir%\test2.txt"
(
echo ##########
echo #O....#O##
echo #.....#.##
echo #O....#O##
echo ##########
) > "%test2%"

echo Input file:
type "%test2%"
echo.
echo Result:
fill.exe "%test2%" "%temp_dir%\out2.txt" > "%temp_dir%\output2.txt" 2>&1
type "%temp_dir%\out2.txt"

REM Check if all O's are replaced
set "o_count=0"
for /f "tokens=*" %%a in ('type "%temp_dir%\out2.txt" ^| findstr "O"') do set /a o_count+=1
if !o_count! equ 0 (
    echo   [PASS] All areas filled correctly
    set /a PASSED+=1
) else (
    echo   [FAIL] Not all areas filled (!o_count! O's remain)
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 3: Fill with obstacles
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Fill with obstacles
echo --------------------------------
set "test3=%temp_dir%\test3.txt"
(
echo ########
echo #O#...#
echo #.#.#.#
echo #...#O#
echo ########
) > "%test3%"

echo Input file:
type "%test3%"
echo.
echo Result:
fill.exe "%test3%" "%temp_dir%\out3.txt" > "%temp_dir%\output3.txt" 2>&1
type "%temp_dir%\out3.txt"

REM Check if fill respected walls
findstr "#" "%temp_dir%\out3.txt" > nul
if !errorlevel! equ 0 (
    findstr "O" "%temp_dir%\out3.txt" | findstr /v "#" > nul
    if !errorlevel! neq 0 (
        echo   [PASS] Fill respected walls correctly
        set /a PASSED+=1
    ) else (
        echo   [FAIL] Fill didn't respect walls properly
        set /a FAILED+=1
    )
) else (
    echo   [FAIL] Walls (#) were removed
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 4: Empty matrix
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Empty matrix
echo -----------------------
set "test4=%temp_dir%\test4.txt"
echo. > "%test4%"

echo Input file:
type "%test4%"
echo Result:
fill.exe "%test4%" "%temp_dir%\out4.txt" > "%temp_dir%\output4.txt" 2>&1
type "%temp_dir%\out4.txt"

REM Check if program handles empty file gracefully
if exist "%temp_dir%\out4.txt" (
    echo   [PASS] Program handled empty file
    set /a PASSED+=1
) else (
    echo   [FAIL] Program failed with empty file
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 5: Maximum size
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Large matrix (100x100)
echo ----------------------------------
set "test5=%temp_dir%\test5.txt"
(
echo ####################################################################################################
echo #O..................................................................................................#
echo #..................................................................................................#
echo #..................................................................................................#
echo #..................................................................................................#
echo ####################################################################################################
) > "%test5%"

echo Result (first 5 lines):
fill.exe "%test5%" "%temp_dir%\out5.txt" > "%temp_dir%\output5.txt" 2>&1
type "%temp_dir%\out5.txt" | findstr /n . | findstr /b [1-5]:

REM Check if output file was created
if exist "%temp_dir%\out5.txt" (
    echo   [PASS] Program handled large matrix
    set /a PASSED+=1
) else (
    echo   [FAIL] Program failed with large matrix
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 6: stdin input, stdout output
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Reading from stdin, writing to stdout
echo -----------------------------------------
(
echo ######
echo #O..##
echo #..O##
echo ######
) | fill.exe > "%temp_dir%\out6.txt" 2>&1
type "%temp_dir%\out6.txt"

REM Check if stdin processing worked
findstr "O" "%temp_dir%\out6.txt" > nul
if !errorlevel! neq 0 (
    echo   [PASS] Stdin input processed correctly
    set /a PASSED+=1
) else (
    echo   [FAIL] Stdin input processing failed
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 7: Error handling - invalid arguments
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - invalid arguments
echo -------------------------
fill.exe wrong1 wrong2 wrong3 > "%temp_dir%\out7.txt" 2>&1
set "exit_code=!errorlevel!"
type "%temp_dir%\out7.txt"

if !exit_code! neq 0 (
    echo   [PASS] Program returned error code for invalid arguments
    set /a PASSED+=1
) else (
    echo   [FAIL] Program should return error code for invalid arguments
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 8: Error handling - non-existent file
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - non-existent file
echo -------------------------
fill.exe nonexistent.txt "%temp_dir%\output.txt" > "%temp_dir%\out8.txt" 2>&1
set "exit_code=!errorlevel!"
type "%temp_dir%\out8.txt"

if !exit_code! neq 0 (
    echo   [PASS] Program returned error code for non-existent file
    set /a PASSED+=1
) else (
    echo   [FAIL] Program should return error code for non-existent file
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 9: Help flag
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Help flag
echo -------------------------
fill.exe -h > "%temp_dir%\out9.txt" 2>&1
type "%temp_dir%\out9.txt"

findstr /i "Usage" "%temp_dir%\out9.txt" > nul
if !errorlevel! equ 0 (
    echo   [PASS] Help message displayed correctly
    set /a PASSED+=1
) else (
    echo   [FAIL] Help message not displayed
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST 10: Comparison with expected output
REM =================================
set /a TOTAL+=1
echo [Test !TOTAL!] Comparison with expected output
echo ------------------------------
set "test10=%temp_dir%\test10.txt"
(
echo ########
echo #O.....#
echo #......#
echo #.....O#
echo ########
) > "%test10%"

set "expected=%temp_dir%\expected10.txt"
(
echo ########
echo #......#
echo #......#
echo #......#
echo ########
) > "%expected%"

echo Input file:
type "%test10%"
echo.
echo Expected result:
type "%expected%"
echo.
fill.exe "%test10%" "%temp_dir%\out10.txt" > "%temp_dir%\output10.txt" 2>&1
echo Actual result:
type "%temp_dir%\out10.txt"
echo.

REM Compare files
fc "%expected%" "%temp_dir%\out10.txt" > nul
if !errorlevel! equ 0 (
    echo   [PASS] Result matches expected output
    set /a PASSED+=1
) else (
    echo   [FAIL] Result does not match expected output!
    set /a FAILED+=1
)
echo.

REM =================================
REM TEST RESULTS SUMMARY
REM =================================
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
echo Temporary files are in: %temp_dir%
echo.

REM =================================
REM CLEANUP
REM =================================
echo Deleting temporary files...
rmdir /s /q "%temp_dir%" >nul 2>&1

if not exist "%temp_dir%" (
    echo [OK] Temporary files successfully deleted
) else (
    echo [FAIL] Failed to delete temporary files
)

echo.
echo Done!
pause