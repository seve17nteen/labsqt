param(
    [Parameter(Mandatory)][string]$Executable,
    [Parameter(Mandatory)][string]$Destination
)

$ErrorActionPreference = 'Stop'
$executablePath = (Resolve-Path -LiteralPath $Executable).Path
$destinationPath = (New-Item -ItemType Directory -Force -Path $Destination).FullName
$package = Join-Path $destinationPath (Split-Path -Leaf $executablePath)
Copy-Item -LiteralPath $executablePath -Destination $package -Force
windeployqt --release --compiler-runtime --no-translations --include-plugins qoffscreen,qsqlite,qsvgicon $package
if ($LASTEXITCODE) { throw "windeployqt завершился с кодом $LASTEXITCODE" }
