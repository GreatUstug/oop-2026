@echo off
setlocal EnableDelayedExpansion

set "EXE=decode.exe"
set "PASSED=0"
set "FAILED=0"
set "TOTAL=0"

if not exist "%EXE%" (
    echo Error: %EXE% not found.
    echo Please build the program first.
    pause
    exit /b 1
)

echo ========================================
echo      TESTING HTML DECODER (%EXE%)
echo ========================================
echo.

REM Helper function to run a decode test
goto Main

:RunDecodeTest
set /a TOTAL+=1
set "T_NAME=%~1"
set "T_INPUT=%~2"
set "T_EXPECT=%~3"

echo [Test !TOTAL!] !T_NAME!

REM Create input file
> test_in.txt echo !T_INPUT!

REM Run program with decode mode
type test_in.txt | "%EXE%" decode > test_out.txt 2>&1

REM Create expected output file
> test_exp.txt echo !T_EXPECT!

REM Compare results (ignoring whitespace)
fc /w test_out.txt test_exp.txt > nul 2>&1
if !errorlevel! equ 0 (
    echo   Input: "!T_INPUT!"
    echo   Expected: "!T_EXPECT!"
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: "!T_INPUT!"
    echo   Expected: "!T_EXPECT!"
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.
goto :eof

:Main
REM Test 1: Empty string
call :RunDecodeTest "Empty string" "" ""

REM Test 2: String without entities
call :RunDecodeTest "No entities" "Hello, World!" "Hello, World!"

REM Test 3: &quot; entity
call :RunDecodeTest "Quote entity" "&quot;Hello&quot;" "\"Hello\""

REM Test 4: &apos; entity
call :RunDecodeTest "Apostrophe entity" "&apos;Hello&apos;" "'Hello'"

REM Test 5: &lt; entity
call :RunDecodeTest "Less than entity" "5 &lt; 10" "5 < 10"

REM Test 6: &gt; entity
call :RunDecodeTest "Greater than entity" "10 &gt; 5" "10 > 5"

REM Test 7: &amp; entity
call :RunDecodeTest "Ampersand entity" "AT&amp;T" "AT&T"

REM Test 8: Multiple entities
call :RunDecodeTest "Multiple entities" "&lt;div&gt;&amp;&quot;Hello&quot;&apos;s&lt;/div&gt;" "<div>&\"Hello\"'s</div>"

REM Test 9: Invalid entity (ampersand only)
call :RunDecodeTest "Invalid entity - ampersand only" "This & that" "This & that"

REM Test 10: Partial entity at end
call :RunDecodeTest "Partial entity at end" "Hello &quot" "Hello &quot"

REM Test 11: Consecutive entities
call :RunDecodeTest "Consecutive entities" "&lt;&lt;&amp;&amp;&gt;&gt;" "<<&&>>"

REM Test 12: Mixed text with entities
call :RunDecodeTest "Mixed text" "Hello &quot;World&quot; &amp; Friends" "Hello \"World\" & Friends"

REM Test 13: Unknown entity
call :RunDecodeTest "Unknown entity" "&unknown; entity" "&unknown; entity"

REM Test 14: Multiple lines
set /a TOTAL+=1
echo [Test !TOTAL!] Multiple lines
> test_in.txt (
echo Line 1: &quot;Quoted&quot;
echo Line 2: 5 &lt; 10
echo Line 3: AT&amp;T
)
type test_in.txt | "%EXE%" decode > test_out.txt 2>&1
> test_exp.txt (
echo Line 1: "Quoted"
echo Line 2: 5 < 10
echo Line 3: AT&T
)
fc /w test_out.txt test_exp.txt > nul 2>&1
if !errorlevel! equ 0 (
    echo   Input: Multi-line text with entities
    echo   Expected: Decoded multi-line text
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: Multi-line text with entities
    echo   Expected: Decoded multi-line text
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Test 15: Help flag
set /a TOTAL+=1
echo [Test !TOTAL!] Help flag
"%EXE%" -h > test_out.txt 2>&1
findstr "Usage" test_out.txt > nul
if !errorlevel! equ 0 (
    echo   Input: decode.exe -h
    echo   Expected: Help message
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: decode.exe -h
    echo   Expected: Help message
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Test 16: Invalid mode
set /a TOTAL+=1
echo [Test !TOTAL!] Invalid mode
echo "test" | "%EXE%" invalid > test_out.txt 2>&1
findstr "Usage" test_out.txt > nul
if !errorlevel! equ 0 (
    echo   Input: decode.exe invalid
    echo   Expected: Usage message
    echo   [PASS] Test passed
    set /a PASSED+=1
) else (
    echo   Input: decode.exe invalid
    echo   Expected: Usage message
    echo   Got:
    type test_out.txt
    echo   [FAIL] Test failed
    set /a FAILED+=1
)
echo.

REM Cleanup
del test_in.txt test_out.txt test_exp.txt 2>nul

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