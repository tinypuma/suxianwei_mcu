::echo "update done"
::echo %1 %2 %3 %4 %5 %6 %7 %8 > log.txt

::set src_dir=%~dp0
set src_dir=%5
for /f "delims=" %%i in ('svn info ^| find "Last Changed Rev"') do set rev=%%i
set rev=%rev:~18%
::echo %src_dir% %rev% %src_dir%"\sdk\include\svnversion.h" > ttt.txt
echo #define SVN_VERSION "%rev%" > %src_dir%"\version.h"
