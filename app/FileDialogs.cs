using System;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Security.Cryptography;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Замена системных окон «Открыть» и «Сохранить»: регистрирует небольшую COM-библиотеку
    /// только для текущего пользователя. Отключение убирает всё, что было записано.
    /// </summary>
    static class FileDialogs
    {
        static readonly string[] Ids = { "{DC1C5A9C-E88A-4dde-A5A1-60F82A20AEF7}", "{C0B4E2F3-BA21-4773-8DBA-335EC946EB8B}" };
        const string Own = @"Software\MacExplorer";

        static RegistryKey Classes(RegistryView view) =>
            RegistryKey.OpenBaseKey(RegistryHive.CurrentUser, view);

        static string Key(string id) => @"Software\Classes\CLSID\" + id;

        static bool Ours(RegistryKey root, string id)
        {
            using var k = root.OpenSubKey(Key(id) + @"\InprocServer32");
            var dll = k?.GetValue("") as string;
            return dll != null && Path.GetFileName(dll).StartsWith("MacDialog", StringComparison.OrdinalIgnoreCase);
        }

        public static bool Enabled
        {
            get
            {
                using var root = Classes(RegistryView.Registry64);
                return Ours(root, Ids[0]);
            }
        }

        static string Extract(string resource, string prefix)
        {
            var bytes = new MemoryStream();
            using (var s = Assembly.GetExecutingAssembly().GetManifestResourceStream(resource))
            {
                if (s == null) throw new InvalidOperationException("В программе нет библиотеки " + resource);
                s.CopyTo(bytes);
            }
            var data = bytes.ToArray();
            string hash;
            using (var sha = SHA1.Create()) hash = BitConverter.ToString(sha.ComputeHash(data), 0, 4).Replace("-", "");
            var dir = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "MacExplorer", "dialog");
            Directory.CreateDirectory(dir);
            var path = Path.Combine(dir, prefix + "-" + hash + ".dll");
            if (!File.Exists(path) || new FileInfo(path).Length != data.Length) File.WriteAllBytes(path, data);
            return path;
        }

        public static void Enable()
        {
            var dll64 = Extract("dialog64.dll", "MacDialog64");
            var dll32 = Extract("dialog32.dll", "MacDialog32");
            using (var own = Registry.CurrentUser.CreateSubKey(Own)) own.SetValue("Exe", Process.GetCurrentProcess().MainModule.FileName);
            foreach (var (view, dll) in new[] { (RegistryView.Registry64, dll64), (RegistryView.Registry32, dll32) })
            {
                using var root = Classes(view);
                foreach (var id in Ids)
                {
                    using var k = root.CreateSubKey(Key(id) + @"\InprocServer32");
                    k.SetValue("", dll);
                    k.SetValue("ThreadingModel", "Apartment");
                }
            }
        }

        public static void Disable()
        {
            foreach (var view in new[] { RegistryView.Registry64, RegistryView.Registry32 })
            {
                using var root = Classes(view);
                foreach (var id in Ids)
                {
                    if (!Ours(root, id)) continue;
                    root.DeleteSubKeyTree(Key(id) + @"\InprocServer32", false);
                    bool empty;
                    using (var k = root.OpenSubKey(Key(id))) empty = k != null && k.SubKeyCount == 0 && k.ValueCount == 0;
                    if (empty) root.DeleteSubKey(Key(id), false);
                }
            }
            Registry.CurrentUser.DeleteSubKeyTree(Own, false);
        }

        /// <summary>После обновления или переноса программы переписывает путь и библиотеки.</summary>
        public static void Repair()
        {
            try { if (Enabled) Enable(); }
            catch { }
        }
    }
}
