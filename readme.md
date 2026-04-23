# Autosar Adaptive platform - Platform Health Management - AGH 2025


<img width="905" height="929" alt="image" src="https://github.com/user-attachments/assets/f01524b7-fb28-40ab-990c-f69ee9e98a20" />




# GoogleTest – szybki start (Windows)

## Wymagania
- Windows
- Visual Studio 2022 (C++ Desktop Development)
- CMake ≥ 3.14

> Na Windowsie używamy MSVC (nie MinGW / GCC).

---

## Budowanie projektu

1. Otwórz konsolę w folderze z projektem

2. Skonfiguruj projekt:
```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
```

3. Zbuduj projekt:
```powershell
cmake --build build --config Debug
```

---

## Uruchamianie testów

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

---




## Build i uruchomienie z Clang

*Ważne aby uruchomić projekt w x64 Native Tools Command Prompt for VS 2022*

```
cmake -S . -B build-clang -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++

cmake --build build-clang

ctest --test-dir build-clang --output-on-failure
```

---

## Analiza pokrycia testami

```
rmdir /s /q build-cov

cmake -S . -B build-cov -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++ -DENABLE_LLVM_COVERAGE=ON

cmake --build build-cov

mkdir build-cov\coverage

set LLVM_PROFILE_FILE=%CD%\build-cov\coverage\phm_tests_%p.profraw

ctest --test-dir build-cov --output-on-failure

llvm-profdata merge -sparse build-cov\coverage\*.profraw -o build-cov\coverage\coverage.profdata

llvm-cov report build-cov\phm_tests.exe -instr-profile=build-cov\coverage\coverage.profdata

llvm-cov show build-cov\phm_tests.exe -instr-profile=build-cov\coverage\coverage.profdata -format=html -output-dir=build-cov\coverage\html -ignore-filename-regex=".*(googletest|googlemock|_deps|tests).*"

start build-cov\coverage\html\index.html
```

---

## Analiza statyczna kodu

```
rmdir /s /q build-analysis build-tidy

cmake -S . -B build-tidy -G Ninja ^
  -DCMAKE_BUILD_TYPE=Debug ^
  -DCMAKE_CXX_COMPILER=clang++ ^
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

del /q clang-tidy.txt 2>nul

for %f in (src\*.cpp) do clang-tidy %f -p build-tidy >> clang-tidy.txt
```





---

## Uwagi
- GoogleTest i GoogleMock są pobierane automatycznie przez CMake (FetchContent)
- Projekt testowy jest budowany jako osobny executable
- Testy można uruchamiać także z Visual Studio Test Explorer




