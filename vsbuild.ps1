param(
    [ValidateSet('build', 'test', 'rebuild')]
    [string]$Action = 'build'
)

$vs = "F:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"
$root = $PSScriptRoot
$build = Join-Path $root "build"

if (-not (Test-Path $build)) {
    New-Item -ItemType Directory -Path $build -Force | Out-Null
}

switch ($Action) {
    'build' {
        cmd.exe /c "call `"$vs`" -arch=x64 -host_arch=x64 && cd /d $build && cmake -G Ninja -DCMAKE_C_COMPILER=cl -DCMAKE_BUILD_TYPE=Debug .. 2>&1 && ninja 2>&1"
    }
    'rebuild' {
        if (Test-Path $build) { Remove-Item -Recurse -Force $build }
        New-Item -ItemType Directory -Path $build -Force | Out-Null
        cmd.exe /c "call `"$vs`" -arch=x64 -host_arch=x64 && cd /d $build && cmake -G Ninja -DCMAKE_C_COMPILER=cl -DCMAKE_BUILD_TYPE=Debug .. 2>&1 && ninja 2>&1"
    }
    'test' {
        & (Join-Path $build "tests\test_cart.exe")
    }
}
