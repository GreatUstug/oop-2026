@echo off
echo ============================================
echo Testing replace.exe program
echo ============================================

echo.
echo 1. Test with command line parameters:
echo Creating test file...
echo mama delala pelmeni > test_input.txt
echo ya pokushal plotno >> test_input.txt

echo Running replace "ma" with "mama"...
replace.exe test_input.txt test_output.txt ma mama
echo Result:
type test_output.txt

echo.
echo 2. Test with empty search string:
replace.exe test_input.txt test_output2.txt "" "new text"
echo Result (should be identical to original):
type test_output2.txt

echo.
echo 3. Test with potential infinite loop (replace "ma" with "mama"):
echo ma ma ma > test_input2.txt
replace.exe test_input2.txt test_output3.txt ma mama
echo Result:
type test_output3.txt

echo.
echo 4. Test with assignment example (1231234 in 12312312345):
echo 12312312345 > test_input3.txt
replace.exe test_input3.txt test_output4.txt 1231234 XYZ
echo Result (should be: 123XYZ5):
type test_output4.txt

echo.
echo 5. Test with large file:
echo Creating large file...
for /L %%i in (1,1,100) do (
    echo This is test line %%i with ma ma ma >> big_input_temp.txt
)
move big_input_temp.txt big_input.txt

echo Running replace...
replace.exe big_input.txt big_output.txt ma mama
echo Checking first few lines of result:
for /f "tokens=*" %%a in ('findstr /n "^" big_output.txt ^| findstr "^1:"') do set firstline=%%a
if defined firstline echo %firstline%
for /f "tokens=*" %%a in ('findstr /n "^" big_output.txt ^| findstr "^2:"') do set secondline=%%a
if defined secondline echo %secondline%

echo.
echo 6. Test with non-existent file:
replace.exe nonexistent.txt output.txt test replace

echo.
echo 7. Test stdin mode:
echo ma > stdin_input.txt
echo mama >> stdin_input.txt
echo mama delala pelmeni >> stdin_input.txt
echo Running with input redirection...
replace.exe < stdin_input.txt

echo.
echo 8. Test stdin mode with error (only one line):
echo hello > stdin_error.txt
echo Testing stdin with only one line (should show ERROR)...
replace.exe < stdin_error.txt

echo.
echo 9. Test help:
replace.exe -h

echo.
echo ============================================
echo Cleaning temporary files...
del test_input*.txt 2>nul
del test_output*.txt 2>nul
del big_input.txt 2>nul
del big_output.txt 2>nul
del stdin_input.txt 2>nul
del stdin_error.txt 2>nul

echo Testing completed!
pause