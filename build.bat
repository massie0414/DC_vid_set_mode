@echo off
rem DreamSDK の環境で make を実行します
set MSYSTEM=MSYS
set CHERE_INVOKING=1
C:\DreamSDK\usr\bin\bash.exe -l -c "make %*"
