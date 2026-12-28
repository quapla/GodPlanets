# GodPlanets im Browser, nur auf diesem Rechner / only on this computer: http://localhost:8070/
# Der Port bleibt immer gleich: der Browser merkt sich die Spiele zu dieser Adresse.
# The port is always the same: the browser keeps the games for this address.
$root = $PSScriptRoot; $url = "http://localhost:8070/"
function Start-Listener { $n = New-Object System.Net.HttpListener; $n.Prefixes.Add($url); try { $n.Start(); return $n } catch { $script:why = "$_"; return $null } }
# ein frueherer Starter, dessen Fenster geschlossen wurde: nur PowerShell mit server.ps1 aus einem GodPlanets-Ordner
function Stop-Old {
  foreach ($p in @(Get-CimInstance Win32_Process -Filter "Name='powershell.exe' OR Name='pwsh.exe'" -ErrorAction SilentlyContinue)) {
    if ($p.ProcessId -ne $PID -and $p.CommandLine -match '-File\s+"?([^"]*server\.ps1)"?\s*$') {
      $d = Split-Path $Matches[1]
      if ((Test-Path (Join-Path $d "vpa64.wasm")) -and (Test-Path (Join-Path $d "bridge.js"))) { Write-Host "Beende den alten Starter / stopping the old one ($($p.ProcessId))"; Stop-Process -Id $p.ProcessId -Force }
    }
  }
}
$l = Start-Listener
if (-not $l) { Stop-Old; Start-Sleep -Milliseconds 1500; $l = Start-Listener }
if (-not $l) { Write-Host "Port 8070 ist belegt / is in use: $why"; Write-Host "Bitte Windows neu starten oder das andere Programm schliessen. / Please restart Windows or close the other program."; Read-Host; exit 1 }
Write-Host "GodPlanets: $url   (Fenster schliessen = beenden / close the window to stop)"
if (-not $env:GP_NOBROWSER) { Start-Process $url }
$mime = @{ ".html" = "text/html; charset=utf-8"; ".js" = "text/javascript"; ".wasm" = "application/wasm"; ".png" = "image/png" }
try {
  while ($l.IsListening) {
    $t = $l.GetContextAsync(); while (-not $t.Wait(300)) { }      # kurz warten statt ewig: so endet es mit dem Fenster / ends with the window
    $c = $t.Result; $r = $c.Response
    try {
      $p = [Uri]::UnescapeDataString($c.Request.Url.AbsolutePath).TrimStart("/"); if ($p -eq "") { $p = "index.html" }
      $f = [IO.Path]::GetFullPath([IO.Path]::Combine($root, $p))
      if ($f.StartsWith($root + [IO.Path]::DirectorySeparatorChar) -and [IO.File]::Exists($f)) {
        $m = $mime[[IO.Path]::GetExtension($f).ToLower()]; if (-not $m) { $m = "application/octet-stream" }
        $b = [IO.File]::ReadAllBytes($f); $r.ContentType = $m; $r.Headers.Add("Cache-Control", "no-cache"); $r.ContentLength64 = $b.Length; $r.OutputStream.Write($b, 0, $b.Length)
      } else { $r.StatusCode = 404 }
    } catch { } finally { $r.Close() }
  }
} finally { $l.Stop(); $l.Close() }
