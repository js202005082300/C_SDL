@echo off
rem Version enrichie du jeu de vaisseau (src_plus), ajoute avec Claude Code le 2026-12-25

make -f Makefile.plus
if exist ".\bin\prog_plus.exe" ( .\bin\prog_plus.exe )
pause
