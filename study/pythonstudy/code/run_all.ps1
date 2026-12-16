# ============================================================
# 依次运行 ch01 ~ ch07 的配套源码
# 用法（在 code 目录下）:
#     .\run_all.ps1
# 如果提示"禁止运行脚本":
#     powershell -ExecutionPolicy Bypass -File .\run_all.ps1
# ============================================================

$python = "python"
if (Test-Path "G:\python\python.exe") { $python = "G:\python\python.exe" }

Write-Host "解释器: " -NoNewline
& $python --version

$root = if ($PSScriptRoot) { $PSScriptRoot } else { (Get-Location).Path }
$ok = 0
$fail = 0

foreach ($f in Get-ChildItem -Path $root -Filter 'ch*.py' | Sort-Object Name) {
    Write-Host ""
    Write-Host ("=" * 60) -ForegroundColor DarkGray
    Write-Host "运行 $($f.Name)" -ForegroundColor Cyan
    Write-Host ("=" * 60) -ForegroundColor DarkGray
    & $python $f.FullName
    if ($LASTEXITCODE -eq 0) {
        $ok++
    } else {
        $fail++
        Write-Host "失败: $($f.Name)" -ForegroundColor Red
    }
}

Write-Host ""
if ($fail -eq 0) {
    Write-Host "全部 $ok 个示例运行成功" -ForegroundColor Green
} else {
    Write-Host "$fail 个示例失败" -ForegroundColor Red
    exit 1
}
