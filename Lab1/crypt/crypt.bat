@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

set "EXE=crypt.exe"
set "PASSED=0"
set "FAILED=0"
set "TOTAL=0"

echo ========================================
echo      TESTING %EXE% PROGRAM
echo ========================================
echo.

REM Check if executable exists
if not exist "%EXE%" (
    echo [ERROR] %EXE% not found!
    pause
    exit /b 1
)

REM Create test folder
set "test_dir=test_files"
if not exist "%test_dir%" mkdir "%test_dir%"
echo Test files will be saved in: %test_dir%\
echo.

REM ========== TEST 1: Simple text encryption/decryption ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Basic encryption and decryption
echo Hello World! > "%test_dir%\test.txt"
echo   Input: Hello World! (key=42)
echo   Process: encrypt ^> decrypt

crypt.exe crypt "%test_dir%\test.txt" "%test_dir%\encrypted.bin" 42
crypt.exe decrypt "%test_dir%\encrypted.bin" "%test_dir%\decrypted.txt" 42

fc "%test_dir%\test.txt" "%test_dir%\decrypted.txt" >nul
if !errorlevel! equ 0 (
    echo   [PASS] Original and decrypted files match
    set /a PASSED+=1
) else (
    echo   [FAIL] Decrypted file differs from original
    echo   Original: Hello World!
    echo   Decrypted:
    type "%test_dir%\decrypted.txt"
    set /a FAILED+=1
)
echo.

REM ========== TEST 2: Different keys produce different encryption ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Different keys produce different encrypted files
echo Test data > "%test_dir%\keytest.txt"

crypt.exe crypt "%test_dir%\keytest.txt" "%test_dir%\key10.bin" 10
crypt.exe crypt "%test_dir%\keytest.txt" "%test_dir%\key20.bin" 20

fc "%test_dir%\key10.bin" "%test_dir%\key20.bin" >nul
if !errorlevel! neq 0 (
    echo   Input: Same file with keys 10 and 20
    echo   [PASS] Encrypted files are different
    set /a PASSED+=1
) else (
    echo   Input: Same file with keys 10 and 20
    echo   [FAIL] Encrypted files are identical
    set /a FAILED+=1
)
echo.

REM ========== TEST 3: Encryption with key 10 and decryption with same key ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Key 10 encryption/decryption
crypt.exe decrypt "%test_dir%\key10.bin" "%test_dir%\key10_dec.txt" 10

fc "%test_dir%\keytest.txt" "%test_dir%\key10_dec.txt" >nul
if !errorlevel! equ 0 (
    echo   Input: File encrypted with key 10
    echo   [PASS] Successfully decrypted with key 10
    set /a PASSED+=1
) else (
    echo   Input: File encrypted with key 10
    echo   [FAIL] Decryption with key 10 failed
    echo   Expected: Test data
    echo   Got:
    type "%test_dir%\key10_dec.txt"
    set /a FAILED+=1
)
echo.

REM ========== TEST 4: Encryption with key 20 and decryption with same key ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Key 20 encryption/decryption
crypt.exe decrypt "%test_dir%\key20.bin" "%test_dir%\key20_dec.txt" 20

fc "%test_dir%\keytest.txt" "%test_dir%\key20_dec.txt" >nul
if !errorlevel! equ 0 (
    echo   Input: File encrypted with key 20
    echo   [PASS] Successfully decrypted with key 20
    set /a PASSED+=1
) else (
    echo   Input: File encrypted with key 20
    echo   [FAIL] Decryption with key 20 failed
    echo   Expected: Test data
    echo   Got:
    type "%test_dir%\key20_dec.txt"
    set /a FAILED+=1
)
echo.

REM ========== TEST 5: Wrong key decryption ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Decryption with wrong key
crypt.exe decrypt "%test_dir%\key10.bin" "%test_dir%\wrong_key.txt" 30

fc "%test_dir%\keytest.txt" "%test_dir%\wrong_key.txt" >nul
if !errorlevel! neq 0 (
    echo   Input: File encrypted with key 10, decrypted with key 30
    echo   [PASS] Wrong key produced different output (as expected)
    set /a PASSED+=1
) else (
    echo   Input: File encrypted with key 10, decrypted with key 30
    echo   [FAIL] Wrong key produced same output (unexpected)
    set /a FAILED+=1
)
echo.

REM ========== TEST 6: Empty file ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Empty file handling
type nul > "%test_dir%\empty.txt"

crypt.exe crypt "%test_dir%\empty.txt" "%test_dir%\empty_enc.bin" 42
crypt.exe decrypt "%test_dir%\empty_enc.bin" "%test_dir%\empty_dec.txt" 42

for %%i in ("%test_dir%\empty_dec.txt") do set size=%%~zi
if !size! equ 0 (
    echo   Input: Empty file
    echo   [PASS] Empty file handled correctly
    set /a PASSED+=1
) else (
    echo   Input: Empty file
    echo   [FAIL] Empty file processing failed
    echo   Expected size: 0, Got size: !size!
    set /a FAILED+=1
)
echo.

REM ========== TEST 7: Error handling - invalid key ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - invalid key (999)
crypt.exe crypt "%test_dir%\test.txt" "%test_dir%\output.bin" 999 2> "%test_dir%\error.txt"
if !errorlevel! neq 0 (
    findstr "Key must be number between 0 and 255" "%test_dir%\error.txt" >nul
    if !errorlevel! equ 0 (
        echo   Input: crypt test.txt output.bin 999
        echo   [PASS] Invalid key error detected
        set /a PASSED+=1
    ) else (
        echo   Input: crypt test.txt output.bin 999
        echo   [FAIL] Wrong error message
        echo   Got error:
        type "%test_dir%\error.txt"
        set /a FAILED+=1
    )
) else (
    echo   Input: crypt test.txt output.bin 999
    echo   [FAIL] Should have failed with invalid key
    set /a FAILED+=1
)
echo.

REM ========== TEST 8: Error handling - non-existent file ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - non-existent file
crypt.exe crypt "nonexistent.txt" "%test_dir%\output.bin" 42 2> "%test_dir%\error2.txt"
if !errorlevel! neq 0 (
    findstr "Error occured while opening files" "%test_dir%\error2.txt" >nul
    if !errorlevel! equ 0 (
        echo   Input: crypt nonexistent.txt output.bin 42
        echo   [PASS] File not found error detected
        set /a PASSED+=1
    ) else (
        echo   Input: crypt nonexistent.txt output.bin 42
        echo   [FAIL] Wrong error message
        echo   Got error:
        type "%test_dir%\error2.txt"
        set /a FAILED+=1
    )
) else (
    echo   Input: crypt nonexistent.txt output.bin 42
    echo   [FAIL] Should have failed with non-existent file
    set /a FAILED+=1
)
echo.

REM ========== TEST 9: Error handling - wrong arguments count ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - wrong arguments count
crypt.exe crypt test.txt output.bin 2> "%test_dir%\error3.txt"
if !errorlevel! neq 0 (
    findstr "Invalid arguments count" "%test_dir%\error3.txt" >nul
    if !errorlevel! equ 0 (
        echo   Input: crypt test.txt output.bin (missing key)
        echo   [PASS] Invalid arguments error detected
        set /a PASSED+=1
    ) else (
        echo   Input: crypt test.txt output.bin (missing key)
        echo   [FAIL] Wrong error message
        echo   Got error:
        type "%test_dir%\error3.txt"
        set /a FAILED+=1
    )
) else (
    echo   Input: crypt test.txt output.bin (missing key)
    echo   [FAIL] Should have failed with wrong arguments count
    set /a FAILED+=1
)
echo.

REM ========== TEST 10: Error handling - invalid mode ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - invalid mode
crypt.exe invalid "%test_dir%\test.txt" "%test_dir%\output.bin" 42 2> "%test_dir%\error4.txt"
if !errorlevel! neq 0 (
    findstr "First argument should be" "%test_dir%\error4.txt" >nul
    if !errorlevel! equ 0 (
        echo   Input: invalid test.txt output.bin 42
        echo   [PASS] Invalid mode error detected
        set /a PASSED+=1
    ) else (
        echo   Input: invalid test.txt output.bin 42
        echo   [FAIL] Wrong error message
        echo   Got error:
        type "%test_dir%\error4.txt"
        set /a FAILED+=1
    )
) else (
    echo   Input: invalid test.txt output.bin 42
    echo   [FAIL] Should have failed with invalid mode
    set /a FAILED+=1
)
echo.

REM ========== TEST 11: Error handling - non-numeric key ==========
set /a TOTAL+=1
echo [Test !TOTAL!] Error handling - non-numeric key
crypt.exe crypt "%test_dir%\test.txt" "%test_dir%\output.bin" abc 2> "%test_dir%\error5.txt"
if !errorlevel! neq 0 (
    findstr "Key must be number" "%test_dir%\error5.txt" >nul
    if !errorlevel! equ 0 (
        echo   Input: crypt test.txt output.bin abc
        echo   [PASS] Non-numeric key error detected
        set /a PASSED+=1
    ) else (
        echo   Input: crypt test.txt output.bin abc
        echo   [FAIL] Wrong error message
        echo   Got error:
        type "%test_dir%\error5.txt"
        set /a FAILED+=1
    )
) else (
    echo   Input: crypt test.txt output.bin abc
    echo   [FAIL] Should have failed with non-numeric key
    set /a FAILED+=1
)
echo.

REM ========== TEST RESULTS ==========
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
echo Test files are saved in %test_dir% folder
echo.

pause