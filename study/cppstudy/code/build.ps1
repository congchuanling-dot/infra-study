# ============================================================
# 一键编译 code/ 下所有章节示例
# 用法（在 code 目录下）:
#     .\build.ps1
# 如果提示"禁止运行脚本"，改用:
#     powershell -ExecutionPolicy Bypass -File .\build.ps1
# ============================================================

$ErrorActionPreference = 'Continue'
$root = if ($PSScriptRoot) { $PSScriptRoot } else { (Get-Location).Path }

Write-Host "编译器: " -NoNewline
g++ --version | Select-Object -First 1

$files = Get-ChildItem -Path $root -Filter 'ch*.cpp' | Sort-Object Name
if (-not $files) {
    Write-Host "没有找到 ch*.cpp 文件" -ForegroundColor Red
    exit 1
}

$failed = 0
foreach ($f in $files) {
    $exe = Join-Path $root ($f.BaseName + '.exe')
    Write-Host ("编译 {0,-24}" -f $f.Name) -NoNewline

    $output = & g++ -std=c++17 -Wall -Wextra -O2 $f.FullName -o $exe 2>&1
    if ($LASTEXITCODE -eq 0) {
        if ($output) {
            Write-Host " OK (有警告)" -ForegroundColor Yellow
            $output | ForEach-Object { Write-Host "    $_" -ForegroundColor Yellow }
        } else {
            Write-Host " OK" -ForegroundColor Green
        }
    } else {
        Write-Host " 失败" -ForegroundColor Red
        $output | ForEach-Object { Write-Host "    $_" -ForegroundColor Red }
        $failed++
    }
}

Write-Host ""
if ($failed -eq 0) {
    Write-Host "全部编译成功。运行任意一个：" -ForegroundColor Green
    Write-Host "    .\ch01.exe"
    Write-Host "    .\ch07.exe"
} else {
    Write-Host "$failed 个文件编译失败" -ForegroundColor Red
    exit 1
}
