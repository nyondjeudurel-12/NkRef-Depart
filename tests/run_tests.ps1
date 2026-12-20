# Arrêter le script dès qu'une commande échoue.
$ErrorActionPreference = "Stop"

# Se placer à la racine du projet.
Set-Location (Split-Path $PSScriptRoot -Parent)

Write-Host "`n=== TESTS AUTOMATIQUES NKREF ===" -ForegroundColor Cyan

# Compiler le programme de test.
clang++ -std=c++17 -Wall `
    -I ".\Kits\NKCanvasReseau-1.1.0-windows-x86_64-clang18-libcxx-statique\NKCanvasReseau\include" `
    -I ".\src" `
    -c ".\tests\test_serialisation.cpp" `
    -o ".\tests\test_serialisation.o"

if ($LASTEXITCODE -ne 0) {
    Write-Host "ECHEC : compilation" -ForegroundColor Red
    exit 1
}

# Créer l'exécutable.
clang++ ".\tests\test_serialisation.o" `
    -L".\Kits\NKCanvasReseau-1.1.0-windows-x86_64-clang18-libcxx-statique\NKCanvasReseau\lib\Debug-Windows" `
    "-Wl,--start-group" `
    -lNKContainers -lNKMath -lNKMemory -lNKCore `
    "-Wl,--end-group" `
    -static -o ".\tests\test_serialisation.exe"

if ($LASTEXITCODE -ne 0) {
    Write-Host "ECHEC : edition de liens" -ForegroundColor Red
    exit 1
}

# Lancer le test.
& ".\tests\test_serialisation.exe"

if ($LASTEXITCODE -ne 0) {
    Write-Host "ECHEC : test de serialisation" -ForegroundColor Red
    exit 1
}

Write-Host "`nSUCCES : tous les tests sont passes." -ForegroundColor Green
exit 0

