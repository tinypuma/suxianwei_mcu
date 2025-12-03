
@echo off
setlocal enabledelayedexpansion 

::1 step generate elf file
::2 step execute this bat file
::3 step generate bin file

set p1=%1

SET ELF_FILE_NAME=GC9005LIB.elf
SET MID_FILE_NAME=GC9005LIB_mid.bin
SET BIN_FILE_NAME=GC9005LIB_bak.bin

IF exist "%ELF_FILE_NAME%" (

  %p1%/NUCLEI/RISC-V-GCC-NUCLEI/2022.05/bin/riscv-nuclei-elf-objcopy -O binary "GC9005LIB.elf"  "%MID_FILE_NAME%"
  
  for %%a in (%MID_FILE_NAME%) do set /a mid_file_size=%%~za
  
  set /a remainder=mid_file_size %% 4
  if !remainder! neq 0 (
    set /a padding_bytes=4 - !remainder!
  ) else (
    set padding_bytes=0
  )
  
  for /l %%i in (1,1,!padding_bytes!) do (
    echo... >> temp_padding.bin
  )
  
  echo "Generate GC9005LIB_bak.bin"
  copy /b /y %MID_FILE_NAME% + temp_padding.bin %BIN_FILE_NAME%
  
  DEL /F /Q temp_padding.bin
  DEL /F /Q %MID_FILE_NAME%
  
  echo "Add CRC32  At the end of the document"
  echo "-------------------------------------"
  for %%b in (%BIN_FILE_NAME%) do set bin_file_size=%%~zb
  echo "C:\SREC\srec_cat.exe %BIN_FILE_NAME% -Binary -crop 0 !bin_file_size! -crc32-b-e !bin_file_size! -o cpu0.bin -Binary"
  C:\SREC\srec_cat.exe %BIN_FILE_NAME% -Binary -crop 0 !bin_file_size! -crc32-l-e !bin_file_size! -o cpu0.bin -Binary
  echo "-------------------------------------"
  echo "Add CRC32 Success!"
  
  echo "Delete GC9005LIB_bak.bin"
  DEL /F /Q %BIN_FILE_NAME%
  exit


) ELSE (

  echo "No %ELF_FILE_NAME%, please try to compile again."
  exit

)







