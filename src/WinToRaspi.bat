@REM File "WinToRaspi.bat"
@REM WinSCP.exe sftp://automate:automate@54.179.19.216/tmp/
@REM "C:\Program Files (x86)\WinSCP\WinSCP.exe" "C:\My Documents\prt\Trix\code\trixLcd\V14.txt" "C:\My Documents\prt\Trix\code"
@REM xcopy "C:\My Documents\prt\Trix\code\trixLcd\V14.txt" "C:\My Documents\prt\Trix\code"
@REM copiando !!!!

@REM scp /destination/filename pi@19X.XXX.XXX.XXX:destination/path (substituting raspberrypi.local for your device’s IP address)


@REM "D:\Program Files (x86)\WinSCP\WinSCP.exe"

@REM "D:\My Documents\Trix\Code\lcd\Code\src\*.*"

@REM "D:\Program Files (x86)\WinSCP\WinSCP.exe" /ini=null /script="D:\My Documents\Trix\Code\lcd\Code\arielscript.txt"

@REM "D:\Program Files (x86)\WinSCP\WinSCP.exe" /ini=null /script=arielscript.txt

@echo on

@REM "D:\Program Files (x86)\WinSCP\WinSCP.exe" /script="D:\My Documents\Trix\Code\lcd\Code\arielscript.txt"

"D:\Program Files (x86)\WinSCP\WinSCP.exe" /ini=null /script=arielscript.txt /log=script.log

