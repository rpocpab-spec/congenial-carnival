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

        public static void Transfer(IEnumerable<string> sources, string targetDir, bool move)
        {
            foreach (var src in sources.ToList())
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
                try
                {
                    if (isDir && move) FileSystem.MoveDirectory(src, dst, Ui);
                    else if (isDir) FileSystem.CopyDirectory(src, dst, Ui);
                    else if (move) FileSystem.MoveFile(src, dst, Ui);
                    else FileSystem.CopyFile(src, dst, Ui);
                }
                catch (OperationCanceledException) { return; }
            }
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
