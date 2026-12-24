param(
    [Parameter(Mandatory)] [string]$Version,
    [Parameter(Mandatory)] [string]$BaseUrl
)

$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force -Path "deps\_dl" | Out-Null
New-Item -ItemType Directory -Force -Path "deps\wgpu-gnu" | Out-Null

# Example: fetch MSVC or GNU archive depending on your workflow
$zip = "deps\_dl\wgpu-windows-x86_64-gnu-release.zip"
Invoke-WebRequest -Uri "$BaseUrl/wgpu-windows-x86_64-gnu-release.zip" -OutFile $zip
tar.exe -xf "deps\_dl\wgpu-windows-x86_64-gnu-release.zip" -C "deps\wgpu-gnu"