param([switch]$Restore)
$key = 'HKCU:\Control Panel\Cursors'
$backup = Join-Path $PSScriptRoot 'backup.json'
$roles = 'Arrow','Help','AppStarting','Wait','Crosshair','IBeam','NWPen','No','SizeNS','SizeWE','SizeNWSE','SizeNESW','SizeAll','UpArrow','Hand'
$mine = @{
  Arrow = 'arrow.cur'
  Help = 'help.cur'
  AppStarting = 'busybutclickable.ani'
  Wait = 'wait.ani'
  Crosshair = 'cross.cur'
  IBeam = 'ibeam.cur'
  No = 'notallowed.cur'
  SizeNS = 'resizenorthsouth.cur'
  SizeWE = 'resizeeastwest.cur'
  SizeNWSE = 'resizenorthwestsoutheast.cur'
  SizeNESW = 'resizenortheastsouthwest.cur'
  SizeAll = 'move.cur'
  Hand = 'pointinghand.cur'
}
if ($Restore) {
  if (-not (Test-Path $backup)) { Write-Host 'Нечего возвращать'; return }
  $old = Get-Content $backup -Raw -Encoding UTF8 | ConvertFrom-Json
  foreach ($p in $old.PSObject.Properties) { Set-ItemProperty $key -Name $p.Name -Value $p.Value }
} else {
  if (-not (Test-Path $backup)) {
    $old = @{}
    $item = Get-Item $key
    foreach ($r in $roles + '(default)') { $n = $r -replace '\(default\)',''; $old[$r] = [string]$item.GetValue($n, '', 'DoNotExpandEnvironmentNames') }
    $old | ConvertTo-Json | Set-Content $backup -Encoding UTF8
  }
  foreach ($r in $mine.Keys) { Set-ItemProperty $key -Name $r -Value (Join-Path $PSScriptRoot ('cursors\' + $mine[$r])) }
  Set-ItemProperty $key -Name '(default)' -Value 'macOS Catalina'
}
Add-Type -Namespace W -Name U -MemberDefinition '[DllImport("user32.dll")] public static extern bool SystemParametersInfo(int a, int b, System.IntPtr c, int d);'
[void][W.U]::SystemParametersInfo(0x57, 0, [IntPtr]::Zero, 3)
Write-Host 'Готово'
