@echo off
"C:\Program Files\Microchip\xc8\v4.00\bin\xc8-cc.exe" -mcpu=18F6722 -mdfp="M:\Sem7\EMbe sec\project\dfp\xc8" main.c devices.c temperature.c light.c display.c keypad.c timer.c security.c -o main.hex
pause
