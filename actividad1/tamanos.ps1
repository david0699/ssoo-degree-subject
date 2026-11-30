$ErrorActionPreference = 'Stop'

try {
    $fileName = 'file_list.txt'
    $executable = Join-Path (Get-Location).Path 'lista_size.exe'

    Write-Host "== Running lista_size.exe to list file sizes in test_files/ and save to $fileName ==`n"
    & $executable $fileName
    if ($LASTEXITCODE -ne 0) {
        throw "lista_size.exe failed with exit code $LASTEXITCODE."
    }

    Write-Host '== Getting directory size, max file size and min file size =='

    # Sum file lengths recursively; this is the logical size, not disk usage.
    [decimal]$directorySize = 0
    Get-ChildItem -LiteralPath ./test_files -Force -File -Recurse | ForEach-Object {
        $directorySize += $_.Length
    }

    $minSize = $null
    $maxSize = $null
    foreach ($line in Get-Content -LiteralPath $fileName) {
        if ($line -match ', Size: (\d+) bytes$') {
            $size = [uint64]$Matches[1]
            if ($null -eq $minSize -or $size -lt $minSize) { $minSize = $size }
            if ($null -eq $maxSize -or $size -gt $maxSize) { $maxSize = $size }
        }
    }

    Write-Host "Directory size: $directorySize bytes"
    Write-Host "Max file size: $maxSize bytes"
    Write-Host "Min file size: $minSize bytes"
} catch {
    [Console]::Error.WriteLine($_.Exception.Message)
    exit 1
}
