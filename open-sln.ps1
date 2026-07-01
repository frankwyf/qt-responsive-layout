cmake --preset vs2022-x64
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Start-Process "build/vs2022-x64/QtResponsiveLayout.sln"
