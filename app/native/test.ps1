# Проверка подмены окон настоящими OpenFileDialog / SaveFileDialog (как их вызывает обычная программа).
param([string]$Dll, [string]$Out, [string]$Exe)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force $Out | Out-Null
$log = Join-Path $Out 'log.txt'
"bits=$([IntPtr]::Size * 8)" | Set-Content $log -Encoding UTF8
function Check($what, $ok) { $m = if ($ok) { 'ok   ' } else { 'FAIL ' }; "$m$what" | Add-Content $log -Encoding UTF8 }

try {
Add-Type -AssemblyName System.Windows.Forms
Add-Type @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class Hook {
    [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string f);
    [DllImport("kernel32", CharSet = CharSet.Ansi)] static extern IntPtr GetProcAddress(IntPtr m, string n);
    [DllImport("ole32")] static extern int CoRegisterClassObject(ref Guid clsid, IntPtr unk, int context, int flags, out int cookie);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int GetClassObject(ref Guid clsid, ref Guid iid, out IntPtr obj);
    public static int Register(string dll, string clsid) {
        var m = LoadLibrary(dll);
        if (m == IntPtr.Zero) return -1;
        var get = (GetClassObject)Marshal.GetDelegateForFunctionPointer(GetProcAddress(m, "DllGetClassObject"), typeof(GetClassObject));
        var id = new Guid(clsid);
        var factory = new Guid("00000001-0000-0000-C000-000000000046");
        IntPtr obj; int cookie;
        int hr = get(ref id, ref factory, out obj);
        return hr != 0 ? hr : CoRegisterClassObject(ref id, obj, 1, 1, out cookie);
    }
    delegate bool EnumProc(IntPtr h, IntPtr p);
    [DllImport("user32")] static extern bool EnumThreadWindows(int thread, EnumProc f, IntPtr p);
    [DllImport("user32", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
    [DllImport("user32")] static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32")] static extern bool PostMessage(IntPtr h, int msg, IntPtr w, IntPtr l);
    [DllImport("kernel32")] static extern int GetCurrentThreadId();
    public static int CloseDialogs() {
        int n = 0;
        EnumThreadWindows(GetCurrentThreadId(), (h, p) => {
            var s = new StringBuilder(64); GetClassName(h, s, 64);
            if (s.ToString() == "#32770" && IsWindowVisible(h)) { n++; PostMessage(h, 0x10, IntPtr.Zero, IntPtr.Zero); }
            return true;
        }, IntPtr.Zero);
        return n;
    }
}
'@

$dir = [IO.Path]::GetFullPath((Join-Path $env:TEMP 'pick-test'))   # без коротких имён вида RUNNER~1
New-Item -ItemType Directory -Force "$dir\Папка" | Out-Null
'a' | Set-Content "$dir\alpha.txt"; 'c' | Set-Content "$dir\gamma.txt"; 'b' | Set-Content "$dir\beta.png"

# сведения: берёт ли COM библиотеку из реестра пользователя в этом процессе (с повышенными правами — нет)
Check "open dialog registered: $([Hook]::Register($Dll, 'DC1C5A9C-E88A-4DDE-A5A1-60F82A20AEF7'))" $true
Check "save dialog registered: $([Hook]::Register($Dll, 'C0B4E2F3-BA21-4773-8DBA-335EC946EB8B'))" $true

$script:real = 0
$guard = New-Object System.Windows.Forms.Timer
$guard.Interval = 4000
$guard.add_Tick({ $script:real += [Hook]::CloseDialogs() })

function Run($dlg, $auto) {
    $env:MACEXPLORER_PICK_AUTO = "$Out|$auto"
    $script:real = 0
    $guard.Interval = 25000
    $guard.Start()
    try { return $dlg.ShowDialog() } finally { $guard.Stop() }
}
function NewOpen {
    $d = New-Object System.Windows.Forms.OpenFileDialog
    $d.InitialDirectory = $dir
    $d.Filter = 'Текст|*.txt|Все файлы|*.*'
    $d.RestoreDirectory = $true
    return $d
}

$d = NewOpen
$r = Run $d 'alpha.txt'
Check "open: $r $($d.FileName)" ($r -eq 'OK' -and $d.FileName -eq "$dir\alpha.txt" -and $script:real -eq 0)
Check "open used our window" (Test-Path "$Out\open.png")

$d = NewOpen; $d.Multiselect = $true
$r = Run $d 'alpha.txt;gamma.txt'
Check "multiselect: $r $($d.FileNames -join ', ')" ($r -eq 'OK' -and $d.FileNames.Count -eq 2)

$d = NewOpen
$r = Run $d 'beta.png'
Copy-Item "$Out\open.png" "$Out\open-nothing.png"   # снимок без выбранного файла
Check "file of another type cannot be picked: $r" ($r -eq 'Cancel' -and $script:real -eq 0)

$d = NewOpen
$r = Run $d 'alpha.txt|cancel'
Check "cancel: $r" ($r -eq 'Cancel' -and $script:real -eq 0)

$d = NewOpen
$script:asked = 0
$d.add_FileOk({ param($s, $e) $script:asked++; if ($script:asked -eq 1) { $e.Cancel = $true } })
$r = Run $d 'alpha.txt'
Check "program refuses once, window reopens: $r asked=$($script:asked)" ($r -eq 'OK' -and $script:asked -eq 2)

$s = New-Object System.Windows.Forms.SaveFileDialog
$s.InitialDirectory = $dir
$s.Filter = 'Текст|*.txt'
$s.DefaultExt = 'txt'
$r = Run $s 'новый файл'
Check "save: $r $($s.FileName)" ($r -eq 'OK' -and $s.FileName -eq "$dir\новый файл.txt" -and $script:real -eq 0)

# программа окна выбора пропала — должно открыться обычное окно Windows
Set-ItemProperty HKCU:\Software\MacExplorer -Name Exe -Value 'C:\нет\такой.exe'
$d = NewOpen
$env:MACEXPLORER_PICK_AUTO = "$Out|alpha.txt"
$script:real = 0
$guard.Interval = 4000
$guard.Start(); $r = $d.ShowDialog(); $guard.Stop()
Check "fallback to the Windows window: $r windows=$($script:real)" ($r -eq 'Cancel' -and $script:real -ge 1)
Set-ItemProperty HKCU:\Software\MacExplorer -Name Exe -Value $Exe

# выбор папки
$req = "$Out\request.txt"; $res = "$Out\result.txt"
@('mode=open', 'options=32', 'owner=0', 'client=test', "folder=$dir") | Set-Content $req -Encoding Unicode
$env:MACEXPLORER_PICK_AUTO = "$Out|Папка"
$p = Start-Process $Exe -ArgumentList '--pick', "`"$req`"", "`"$res`"" -PassThru
if (-not $p.WaitForExit(30000)) { $p.Kill() }
$answer = if (Test-Path $res) { Get-Content $res -Encoding Unicode } else { @() }
Check "folder picker: $($answer -join ' ; ')" ($answer -contains "path=$dir\Папка")
Remove-Item $req, $res -ErrorAction SilentlyContinue

if (Test-Path "$Out\picker-error.txt") { Check (Get-Content "$Out\picker-error.txt" -Raw) $false }
}
catch { Check "CRASH $($_.Exception) $($_.ScriptStackTrace)" $false }
"done" | Add-Content $log
