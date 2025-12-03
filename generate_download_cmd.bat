::Used for generating download.cmd script automatically
::by Zhu Jiahai
::2024-02-07

@echo off

set p1=%1
set OUTPUT_PATH=.\..\download
set OUTPUT_FILE_NAME=download.cmd
set OUTPUT_FILE=%OUTPUT_PATH%\%OUTPUT_FILE_NAME%

::make sure DEVICE_NAME is right
set DEVICE_NAME=GC9005_100PIN
set ADDITION_PARA=-ExitOnError -CommanderScript download.jlink

SETLOCAL ENABLEDELAYEDEXPANSION

IF exist "%OUTPUT_FILE%" (

	echo "%OUTPUT_FILE_NAME% already existed"
    exit
  )

) ELSE (


  echo "Generating %OUTPUT_FILE_NAME%"
  echo %p1%/JLink.exe -device %DEVICE_NAME% %ADDITION_PARA%>> %OUTPUT_FILE%
  echo pause>> %OUTPUT_FILE%
  echo "Generate %OUTPUT_FILE_NAME% Successfully."
  exit

)
