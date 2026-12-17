@echo off

cl /nologo /EP /Isource/code /Isource /Isource/base source/code/fajr.cpp > preprocessed.cpp
type preprocessed.cpp


