param([string]$Message = "")

# .vscode 的上一级就是 mvp 仓库根目录。
Set-Location -LiteralPath (Split-Path -Parent $PSScriptRoot)

if ([string]::IsNullOrWhiteSpace($Message))
{
    $Message = Read-Host "Commit description"
}

if ([string]::IsNullOrWhiteSpace($Message))
{
    Write-Host "Cancelled: empty description."
    exit 1
}

git add -A
if ($LASTEXITCODE -ne 0)
{
    exit $LASTEXITCODE
}

$staged = git diff --cached --name-only
if ($LASTEXITCODE -ne 0)
{
    exit $LASTEXITCODE
}

if (-not $staged)
{
    Write-Host "Nothing to commit."
    exit 0
}

Write-Host "Changes to commit:"
$staged | ForEach-Object { Write-Host "  $_" }

git commit -m $Message
if ($LASTEXITCODE -ne 0)
{
    exit $LASTEXITCODE
}

git push
if ($LASTEXITCODE -ne 0)
{
    exit $LASTEXITCODE
}

Write-Host "Done: committed and pushed."
