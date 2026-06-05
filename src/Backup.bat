rem @echo off
@echo ========================================
@echo       Backup
@echo ========================================

set PrjNo=Dual_Scara[Eugene]
set Password=1234
if exist .\exclude.lst set exclude=/exclude:.\exclude.lst
set Time=%date%_%time:~0,2%%time:~3,2%%time:~6,2%

xcopy %exclude% /sedchriy *.* D:\$Backup\QT\%PrjNo%\temp

set exclude=
cd/
cd Program files
cd Bandizip
Bandizip.exe c -p:%Password% D:\$Backup\QT\%PrjNo%\RAON_%PrjNo%_%Time%.zip D:\$Backup\QT\%PrjNo%\temp\
rmdir /s /q D:\$Backup\QT\%PrjNo%\temp
