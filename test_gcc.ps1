echo 'int main() { return 0; }' > C:\tmp\test_c.c
& "C:\msys64\mingw64\bin\gcc.exe" -x c -c -o C:\tmp\test_c.o C:\tmp\test_c.c 2>&1
echo "Exit code: $LASTEXITCODE"