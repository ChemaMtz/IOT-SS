# Script de Verificación Pre-Git
# Ejecuta este script antes de subir a GitHub

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "   Verificación Pre-Git" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$errores = 0
$warnings = 0

# Verificar si existe .gitignore
Write-Host "[1/8] Verificando .gitignore..." -ForegroundColor Yellow
if (Test-Path ".gitignore") {
    Write-Host "✓ .gitignore encontrado" -ForegroundColor Green
} else {
    Write-Host "✗ .gitignore NO encontrado" -ForegroundColor Red
    $errores++
}

# Verificar si existe config.h.example
Write-Host "[2/8] Verificando config.h.example..." -ForegroundColor Yellow
if (Test-Path "config.h.example") {
    Write-Host "✓ config.h.example encontrado" -ForegroundColor Green
} else {
    Write-Host "✗ config.h.example NO encontrado" -ForegroundColor Red
    $errores++
}

# Verificar si existe README.md
Write-Host "[3/8] Verificando README.md..." -ForegroundColor Yellow
if (Test-Path "README.md") {
    Write-Host "✓ README.md encontrado" -ForegroundColor Green
} else {
    Write-Host "✗ README.md NO encontrado" -ForegroundColor Red
    $errores++
}

# Verificar si existe LICENSE
Write-Host "[4/8] Verificando LICENSE..." -ForegroundColor Yellow
if (Test-Path "LICENSE") {
    Write-Host "✓ LICENSE encontrado" -ForegroundColor Green
} else {
    Write-Host "⚠ LICENSE NO encontrado (recomendado)" -ForegroundColor DarkYellow
    $warnings++
}

# Buscar credenciales en archivos .ino
Write-Host "[5/8] Buscando credenciales en archivos .ino..." -ForegroundColor Yellow
$credencialesEncontradas = $false
Get-ChildItem -Recurse -Filter "*.ino" | ForEach-Object {
    $contenido = Get-Content $_.FullName -Raw
    if ($contenido -match 'ssid\s*=\s*"[^T][^U]' -or 
        $contenido -match 'password\s*=\s*"[^T][^U]' -or
        $contenido -match 'MQTT_IP\s*=\s*"\d') {
        Write-Host "⚠ Posibles credenciales encontradas en: $($_.Name)" -ForegroundColor DarkYellow
        $credencialesEncontradas = $true
        $warnings++
    }
}
if (-not $credencialesEncontradas) {
    Write-Host "✓ No se encontraron credenciales en archivos .ino" -ForegroundColor Green
}

# Verificar que config.h existe localmente
Write-Host "[6/8] Verificando archivos config.h locales..." -ForegroundColor Yellow
$configFiles = Get-ChildItem -Recurse -Filter "config.h"
if ($configFiles.Count -gt 0) {
    Write-Host "✓ Archivos config.h encontrados (localmente): $($configFiles.Count)" -ForegroundColor Green
    Write-Host "  Estos NO deben subirse a Git (.gitignore los protege)" -ForegroundColor Gray
} else {
    Write-Host "⚠ No se encontraron archivos config.h" -ForegroundColor DarkYellow
    Write-Host "  Recuerda crear config.h desde config.h.example antes de compilar" -ForegroundColor Gray
}

# Verificar estructura de carpetas
Write-Host "[7/8] Verificando estructura de carpetas..." -ForegroundColor Yellow
$carpetasRequeridas = @("LoRa_MQTT.2Resptor", "LoRa_TTTv1")
$todasExisten = $true
foreach ($carpeta in $carpetasRequeridas) {
    if (-not (Test-Path $carpeta)) {
        Write-Host "✗ Carpeta faltante: $carpeta" -ForegroundColor Red
        $errores++
        $todasExisten = $false
    }
}
if ($todasExisten) {
    Write-Host "✓ Estructura de carpetas correcta" -ForegroundColor Green
}

# Verificar si Git está inicializado
Write-Host "[8/8] Verificando repositorio Git..." -ForegroundColor Yellow
if (Test-Path ".git") {
    Write-Host "✓ Repositorio Git inicializado" -ForegroundColor Green
} else {
    Write-Host "⚠ Git no inicializado. Ejecuta: git init" -ForegroundColor DarkYellow
    $warnings++
}

# Resumen
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "   RESUMEN" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

if ($errores -eq 0 -and $warnings -eq 0) {
    Write-Host "✓ TODO LISTO PARA SUBIR A GIT!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Siguiente paso:" -ForegroundColor Cyan
    Write-Host "  git add ." -ForegroundColor White
    Write-Host "  git commit -m 'Initial commit'" -ForegroundColor White
    Write-Host "  git remote add origin TU_URL" -ForegroundColor White
    Write-Host "  git push -u origin main" -ForegroundColor White
} elseif ($errores -eq 0) {
    Write-Host "⚠ Listo con $warnings advertencia(s)" -ForegroundColor Yellow
    Write-Host "Puedes continuar, pero revisa las advertencias arriba." -ForegroundColor Yellow
} else {
    Write-Host "✗ Encontrados $errores error(es) y $warnings advertencia(s)" -ForegroundColor Red
    Write-Host "Corrige los errores antes de subir a Git." -ForegroundColor Red
}

Write-Host ""
