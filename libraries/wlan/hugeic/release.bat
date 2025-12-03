@echo off

if not exist changelog.txt (
    echo "**** please create changelog.txt ****"
    pause
	exit
)

findstr /ilc:"#define HGIC_VERSION" hgic_def.h > temp.txt

set /P version=<temp.txt
set /P svn_version=<version.h

set version=%version:~0,-1%
set version=%version:~22,20%

set svn_version=%svn_version:~0,-2%
set svn_version=%svn_version:~21,20%
set release_dir=huge-ic-ah-rtos-driver-%version%-%svn_version%
set raw_dir=huge-ic-ah-nonos-driver-%version%-%svn_version%


md %release_dir%
md %release_dir%\sample_code
md %raw_dir%

xcopy /y  *a %release_dir%\
xcopy /y  hgic.h %release_dir%\
xcopy /y  readme.txt %release_dir%\
xcopy /y  sample_code\tcp_test.c %release_dir%\sample_code\
xcopy /y  sample_code\firmware.c %release_dir%\sample_code\

xcopy /y  hgic.h %raw_dir%\
xcopy /y  hgic_raw\* %raw_dir%\

if exist "%release_dir%\*hgicf*.a" ( 
	xcopy /y  sample_code\hgicf_test.c %release_dir%\sample_code\
)

if exist "%release_dir%\*hgics*.a" ( 
	xcopy /y  sample_code\hgics_test.c %release_dir%\sample_code\
	xcopy /y  hgic_smac\umac\umac_config.h %release_dir%\
)

xcopy /y  changelog.txt %release_dir%\

del temp.txt
