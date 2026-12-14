using System;
using System.Linq;
using System.Runtime.InteropServices;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Переключатели панели: «Не беспокоить» и Night Shift (ночной свет Windows).
    /// У Windows для них нет открытого API: первое — служба, которой пользуется сам колокольчик в трее,
    /// второе — запись в реестре, за которой следит система.
    /// </summary>
    static class Toggles
    {
        [ComImport, Guid("6BFF4732-81EC-4FFB-AE67-B6C1BC29631F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        interface IQuietHoursSettings
        {
            [PreserveSig] int Get(out IntPtr profile);
            [PreserveSig] int Set([MarshalAs(UnmanagedType.LPWStr)] string profile);
        }

        const string Free = "Microsoft.QuietHoursProfile.Unrestricted", Quiet = "Microsoft.QuietHoursProfile.PriorityOnly";

        static IQuietHoursSettings Hours() =>
            (IQuietHoursSettings)Activator.CreateInstance(Type.GetTypeFromCLSID(new Guid("F53321FA-34F8-4B7F-B9A3-361877CB94CF")));

        /// <summary>null — узнать не получилось.</summary>
        public static bool? DoNotDisturb
        {
            get
            {
                try
                {
                    if (Hours().Get(out var p) != 0 || p == IntPtr.Zero) return null;
                    var name = Marshal.PtrToStringUni(p);
                    Marshal.FreeCoTaskMem(p);
                    return name != Free;
                }
                catch (Exception) { return null; }
            }
        }

        public static bool SetDoNotDisturb(bool on)
        {
            try { return Hours().Set(on ? Quiet : Free) == 0; }
            catch (Exception) { return false; }
        }

        const string Night = @"Software\Microsoft\Windows\CurrentVersion\CloudStore\Store\DefaultAccount\Current\default$windows.data.bluelightreduction.bluelightreductionstate\windows.data.bluelightreduction.bluelightreductionstate";

        static byte[] NightData()
        {
            try
            {
                using var k = Registry.CurrentUser.OpenSubKey(Night);
                return k?.GetValue("Data") as byte[];
            }
            catch (Exception) { return null; }
        }

        static bool? State(byte[] d) =>
            d == null || d.Length < 30 ? (bool?)null :
            d[18] == 0x15 && d[23] == 0x10 && d[24] == 0 ? true :
            d[18] == 0x13 ? false : (bool?)null;   // незнакомый вид записи — не трогаем

        public static bool? NightShift => State(NightData());

        /// <summary>Новое содержимое записи: вкл добавляет два байта 10 00, выкл убирает; счётчик времени растёт.</summary>
        internal static byte[] Turned(byte[] d, bool on)
        {
            if (State(d) == null || State(d) == on) return null;
            var r = on
                ? d.Take(23).Concat(new byte[] { 0x10, 0x00 }).Concat(d.Skip(23)).ToArray()
                : d.Take(23).Concat(d.Skip(25)).ToArray();
            r[18] = (byte)(on ? 0x15 : 0x13);
            for (int i = 10; i < 15; i++)
                if (r[i] != 0xFF) { r[i]++; break; }
            return r;
        }

        public static bool SetNightShift(bool on)
        {
            var now = NightData();
            if (State(now) == on) return true;
            var next = Turned(now, on);
            if (next == null) return false;
            try
            {
                using (var mine = Registry.CurrentUser.CreateSubKey(@"Software\MacExplorer"))
                    if (mine.GetValue("NightLightBefore") == null) mine.SetValue("NightLightBefore", now, RegistryValueKind.Binary);
                using var k = Registry.CurrentUser.OpenSubKey(Night, true);
                k.SetValue("Data", next, RegistryValueKind.Binary);
                return true;
            }
            catch (Exception) { return false; }
        }
    }
}
