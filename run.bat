@echo off
setlocal
set "SDP=%USERPROFILE%\qnx800"
set "VMDIR=%USERPROFILE%\qnxprojects\targets\qemu-qnx800-x86_64"
set "QEMU=%ProgramFiles%\qemu\qemu-system-x86_64.exe"
set "SSH=%SystemRoot%\System32\OpenSSH\ssh.exe"

echo [1/3] Compilation
call "%SDP%\qnxsdp-env.bat" >nul
@echo off
pushd "%~dp0target"
make
if errorlevel 1 (popd & echo ECHEC de la compilation. & goto :fin)
popd

echo [2/3] VM QNX
tasklist /FI "IMAGENAME eq qemu-system-x86_64.exe" | "%SystemRoot%\System32\find.exe" /I "qemu-system" >nul
if not errorlevel 1 (echo VM deja lancee. & goto :attente)
rem Port 2222 = SSH, accessible depuis ce PC uniquement.Pas de -accel whpx : QNX n'y demarre pas.
start "QNX VM" /D "%VMDIR%" "%QEMU%" -smp 2 -cpu max -m 1G -drive "file=output/disk-qemu.vmdk,if=ide,id=drv0" -netdev "user,id=net0,hostfwd=tcp:127.0.0.1:2222-:22" -device "virtio-net-pci,netdev=net0,mac=52:54:00:8b:7d:cb" -pidfile output/qemu.pid -kernel output/ifs.bin -serial mon:stdio -nographic

:attente
echo Attente du serveur SSH...
set /a essais=0
:boucle
powershell -NoProfile -Command "try{$c=New-Object Net.Sockets.TcpClient('127.0.0.1',2222);$s=$c.GetStream();$s.ReadTimeout=2000;if((New-Object IO.StreamReader($s)).ReadLine() -like 'SSH-*'){exit 0}}catch{};exit 1"
if not errorlevel 1 goto :lancer
set /a essais+=1
if %essais% geq 60 (echo ECHEC : la VM ne repond pas, regarde la fenetre "QNX VM". & goto :fin)
ping -n 3 127.0.0.1 >nul
goto :boucle

:lancer
echo [3/3] Copie et execution (mot de passe de root)
rem Les deux binaires passent par l'entree standard (archive tar) : un seul mot de passe.
tar -cf - -C "%~dp0target" whylate rt_demo | "%SSH%" -o MACs=hmac-sha2-256 -p 2222 root@127.0.0.1 "cd /tmp && tar xf - && chmod +x whylate rt_demo && echo --- whylate list && ./whylate list && echo --- rt_demo && ./rt_demo ; echo --- rt_demo --stress && ./rt_demo --stress"
if errorlevel 1 echo ECHEC de l'execution.

:fin
pause
