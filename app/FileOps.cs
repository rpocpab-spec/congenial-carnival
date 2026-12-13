using System;
using System.Collections.Generic;
using System.Collections.Specialized;
using System.IO;
using System.Linq;
using System.Windows;
using Microsoft.VisualBasic.FileIO;

namespace MacExplorer
{
    /// <summary>Операции идут через оболочку Windows: прогресс, вопросы о замене и корзина стандартные.</summary>
    static class FileOps
    {
        public static bool Quiet; // только для самопроверки
        static UIOption Ui => Quiet ? UIOption.OnlyErrorDialogs : UIOption.AllDialogs;

        public static string FreeName(string dir, string name, bool isDir)
        {
            var path = Path.Combine(dir, name);
            if (!File.Exists(path) && !Directory.Exists(path)) return path;
            var stem = isDir ? name : Path.GetFileNameWithoutExtension(name);
            var ext = isDir ? "" : Path.GetExtension(name);
            for (int i = 1; ; i++)
            {
                path = Path.Combine(dir, stem + (i == 1 ? " — копия" : " — копия " + i) + ext);
                if (!File.Exists(path) && !Directory.Exists(path)) return path;
            }
        }

        /// <summary>Что делать, если имя занято: своё окно вместо окна Windows.</summary>
        public static Func<string, string, bool, bool, bool, (Clash Choice, bool All)> Ask = ConflictDialog.Ask;

        sealed class Run { public bool Move, Many; public Clash? All; }

        public static void Transfer(IEnumerable<string> sources, string targetDir, bool move)
        {
            var list = sources.ToList();
            var run = new Run { Move = move, Many = list.Count > 1 };
            foreach (var src in list)
            {
                var isDir = Directory.Exists(src);
                if (!isDir && !File.Exists(src)) continue;
                var name = Path.GetFileName(src.TrimEnd('\\'));
                var sameDir = string.Equals(Path.GetDirectoryName(src), targetDir.TrimEnd('\\'), StringComparison.OrdinalIgnoreCase)
                              || string.Equals(Path.GetDirectoryName(src), targetDir, StringComparison.OrdinalIgnoreCase);
                if (sameDir && move) continue;
                var dst = sameDir ? FreeName(targetDir, name, isDir) : Path.Combine(targetDir, name);
                if (isDir && (targetDir + "\\").StartsWith(src.TrimEnd('\\') + "\\", StringComparison.OrdinalIgnoreCase))
                    throw new IOException("Нельзя поместить папку внутрь неё самой.");
                if (!Put(src, dst, run)) return;
            }
        }

        /// <summary>Переносит один объект; false — пользователь остановил всё.</summary>
        static bool Put(string src, string dst, Run run)
        {
            var isDir = Directory.Exists(src);
            string aside = null;
            if (File.Exists(dst) || Directory.Exists(dst))
            {
                bool canMerge = isDir && Directory.Exists(dst);
                Clash choice;
                if (run.All != null && (run.All != Clash.Merge || canMerge)) choice = run.All.Value;
                else
                {
                    var answer = Ask(src, Path.GetFileName(dst), run.Many, canMerge, run.Move);
                    choice = answer.Choice;
                    if (answer.All) run.All = choice;
                }
                if (choice == Clash.Stop) return false;
                if (choice == Clash.Skip) return true;
                if (choice == Clash.KeepBoth) dst = FreeName(Path.GetDirectoryName(dst), Path.GetFileName(dst), isDir);
                else if (choice == Clash.Merge)
                {
                    bool many = run.Many;
                    run.Many = true;
                    foreach (var child in Directory.GetFileSystemEntries(src))
                        if (!Put(child, Path.Combine(dst, Path.GetFileName(child)), run)) return false;
                    run.Many = many;
                    if (run.Move && !Directory.EnumerateFileSystemEntries(src).Any()) Directory.Delete(src);
                    return true;
                }
                else
                {
                    if ((src + "\\").StartsWith(dst + "\\", StringComparison.OrdinalIgnoreCase))
                        throw new IOException("Нельзя заменить объект, внутри которого лежит то, что Вы переносите.");
                    // старый объект пока отложен: если копирование сорвётся, он вернётся на место
                    aside = dst + ".~replaced-" + Guid.NewGuid().ToString("N").Substring(0, 8);
                    if (Directory.Exists(dst)) Directory.Move(dst, aside); else File.Move(dst, aside);
                }
            }
            bool done = false;
            try
            {
                if (isDir && run.Move) FileSystem.MoveDirectory(src, dst, Ui);
                else if (isDir) FileSystem.CopyDirectory(src, dst, Ui);
                else if (run.Move) FileSystem.MoveFile(src, dst, Ui);
                else FileSystem.CopyFile(src, dst, Ui);
                done = true;
            }
            catch (OperationCanceledException) { return false; }
            finally
            {
                if (aside != null) Settle(aside, dst, done);
            }
            return true;
        }

        // замена удалась — старое уходит в Корзину под своим именем; нет — возвращается
        static void Settle(string aside, string dst, bool done)
        {
            bool dir = Directory.Exists(aside);
            if (!done)
            {
                if (File.Exists(dst) || Directory.Exists(dst)) return;   // недокопированное не затираем: старое остаётся рядом
                if (dir) Directory.Move(aside, dst); else File.Move(aside, dst);
                return;
            }
            // в Корзине объект должен называться как раньше, поэтому кладём его из временной папки
            var box = dst + ".~old-" + Guid.NewGuid().ToString("N").Substring(0, 8);
            Directory.CreateDirectory(box).Attributes |= FileAttributes.Hidden;
            var old = Path.Combine(box, Path.GetFileName(dst));
            if (dir) Directory.Move(aside, old); else File.Move(aside, old);
            if (dir) FileSystem.DeleteDirectory(old, UIOption.OnlyErrorDialogs, RecycleOption.SendToRecycleBin);
            else FileSystem.DeleteFile(old, UIOption.OnlyErrorDialogs, RecycleOption.SendToRecycleBin);
            Directory.Delete(box);
        }

        public static void Zip(List<string> paths, string dir)
        {
            if (paths.Count == 0) return;
            var name = paths.Count == 1 ? Path.GetFileName(paths[0]) + ".zip" : "Архив.zip";
            using var zip = System.IO.Compression.ZipFile.Open(FreeName(dir, name, false), System.IO.Compression.ZipArchiveMode.Create);
            foreach (var p in paths)
            {
                var root = Path.GetDirectoryName(p).TrimEnd('\\') + "\\";
                var files = Directory.Exists(p) ? Directory.EnumerateFiles(p, "*", System.IO.SearchOption.AllDirectories) : new[] { p };
                foreach (var file in files) System.IO.Compression.ZipFileExtensions.CreateEntryFromFile(zip, file, file.Substring(root.Length).Replace('\\', '/'));
            }
        }

        /// <summary>
        /// Распаковка как в Catalina: рядом с архивом, один элемент как есть, несколько — в папку с именем архива,
        /// ничего не перезаписывая. Возвращает путь к тому, что появилось.
        /// </summary>
        public static string Unzip(string zipPath)
        {
            zipPath = Path.GetFullPath(zipPath);
            var parent = Path.GetDirectoryName(zipPath);
            var temp = Path.Combine(parent, ".unzip-" + Guid.NewGuid().ToString("N").Substring(0, 8));
            var root = temp + "\\";
            try
            {
                Directory.CreateDirectory(temp).Attributes |= FileAttributes.Hidden;
                // имена без пометки UTF-8 в архивах из Windows записаны в кодировке консоли
                var oem = System.Text.Encoding.GetEncoding(System.Globalization.CultureInfo.CurrentCulture.TextInfo.OEMCodePage);
                using (var zip = System.IO.Compression.ZipFile.Open(zipPath, System.IO.Compression.ZipArchiveMode.Read, oem))
                    foreach (var entry in zip.Entries)
                    {
                        var name = entry.FullName.Replace('/', '\\');
                        if (name.StartsWith("__MACOSX\\")) continue;
                        var target = Path.GetFullPath(Path.Combine(temp, name));
                        if (!target.StartsWith(root, StringComparison.OrdinalIgnoreCase)) throw new IOException("В архиве недопустимый путь: " + entry.FullName);
                        if (name.EndsWith("\\")) { Directory.CreateDirectory(target); continue; }
                        Directory.CreateDirectory(Path.GetDirectoryName(target));
                        System.IO.Compression.ZipFileExtensions.ExtractToFile(entry, target, false);
                    }
                var top = new DirectoryInfo(temp).GetFileSystemInfos();
                if (top.Length == 1)
                {
                    var one = Numbered(parent, top[0].Name, top[0] is DirectoryInfo);
                    if (top[0] is DirectoryInfo d) d.MoveTo(one); else ((FileInfo)top[0]).MoveTo(one);
                    return one;
                }
                var all = Numbered(parent, Path.GetFileNameWithoutExtension(zipPath), true);
                Directory.Move(temp, all);
                new DirectoryInfo(all).Attributes &= ~FileAttributes.Hidden;
                return all;
            }
            finally
            {
                if (Directory.Exists(temp)) Directory.Delete(temp, true);
            }
        }

        static string Numbered(string dir, string name, bool isDir)
        {
            var path = Path.Combine(dir, name);
            var stem = isDir ? name : Path.GetFileNameWithoutExtension(name);
            var ext = isDir ? "" : Path.GetExtension(name);
            for (int i = 2; File.Exists(path) || Directory.Exists(path); i++) path = Path.Combine(dir, stem + " " + i + ext);
            return path;
        }

        public static void Trash(IEnumerable<string> paths)
        {
            foreach (var p in paths.ToList())
            {
                try
                {
                    var ui = Quiet ? UIOption.OnlyErrorDialogs : UIOption.AllDialogs;
                    if (Directory.Exists(p)) FileSystem.DeleteDirectory(p, ui, RecycleOption.SendToRecycleBin, UICancelOption.ThrowException);
                    else if (File.Exists(p)) FileSystem.DeleteFile(p, ui, RecycleOption.SendToRecycleBin, UICancelOption.ThrowException);
                }
                catch (OperationCanceledException) { return; }
            }
        }

        public static string Rename(string path, string newName)
        {
            newName = newName.Trim();
            if (newName.Length == 0 || newName == Path.GetFileName(path)) return path;
            if (newName.IndexOfAny(Path.GetInvalidFileNameChars()) >= 0) throw new IOException("В имени есть недопустимые символы.");
            var dst = Path.Combine(Path.GetDirectoryName(path), newName);
            var caseOnly = string.Equals(dst, path, StringComparison.OrdinalIgnoreCase);
            if (!caseOnly && (File.Exists(dst) || Directory.Exists(dst))) throw new IOException("Такое имя уже занято.");
            if (Directory.Exists(path))
            {
                if (caseOnly) { var tmp = path + ".~" + Guid.NewGuid().ToString("N"); Directory.Move(path, tmp); Directory.Move(tmp, dst); }
                else Directory.Move(path, dst);
            }
            else File.Move(path, dst);
            return dst;
        }

        public static string NewFolder(string dir)
        {
            var path = Path.Combine(dir, "Новая папка");
            for (int i = 2; Directory.Exists(path) || File.Exists(path); i++) path = Path.Combine(dir, "Новая папка " + i);
            Directory.CreateDirectory(path);
            return path;
        }

        public static void ToClipboard(IEnumerable<string> paths, bool cut)
        {
            var list = new StringCollection();
            list.AddRange(paths.ToArray());
            if (list.Count == 0) return;
            var data = new DataObject();
            data.SetFileDropList(list);
            data.SetData("Preferred DropEffect", new MemoryStream(BitConverter.GetBytes(cut ? 2 : 5)));
            Clipboard.SetDataObject(data, true);
        }

        public static void Paste(string dir, bool forceMove)
        {
            if (!Clipboard.ContainsFileDropList()) return;
            var cut = forceMove;
            if (Clipboard.GetData("Preferred DropEffect") is MemoryStream m) { var b = m.ToArray(); if (b.Length > 0 && (b[0] & 2) != 0) cut = true; }
            Transfer(Clipboard.GetFileDropList().Cast<string>().ToList(), dir, cut);
            if (cut) Clipboard.Clear();
        }
    }
}
