using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Xml.Linq;

namespace MacExplorer
{
    sealed class Note
    {
        public long Id;
        public string App, Title, Body;
        public DateTime When;
    }

    /// <summary>
    /// Уведомления Windows берутся из её собственной базы (только чтение). Убранное в панели запоминается
    /// у нас; из центра уведомлений самой Windows оно не удаляется.
    /// </summary>
    static class Notifications
    {
        public static string Database = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), @"Microsoft\Windows\Notifications\wpndatabase.db");
        public static string HiddenFile = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), @"MacExplorer\hidden-notifications.txt");

        const string Sqlite = "winsqlite3.dll";
        [DllImport(Sqlite)] internal static extern int sqlite3_open_v2(byte[] name, out IntPtr db, int flags, IntPtr vfs);
        [DllImport(Sqlite)] internal static extern int sqlite3_close(IntPtr db);
        [DllImport(Sqlite)] internal static extern int sqlite3_busy_timeout(IntPtr db, int ms);
        [DllImport(Sqlite)] internal static extern int sqlite3_prepare_v2(IntPtr db, byte[] sql, int bytes, out IntPtr statement, IntPtr tail);
        [DllImport(Sqlite)] internal static extern int sqlite3_step(IntPtr statement);
        [DllImport(Sqlite)] internal static extern int sqlite3_finalize(IntPtr statement);
        [DllImport(Sqlite)] static extern long sqlite3_column_int64(IntPtr statement, int i);
        [DllImport(Sqlite)] static extern IntPtr sqlite3_column_blob(IntPtr statement, int i);
        [DllImport(Sqlite)] static extern int sqlite3_column_bytes(IntPtr statement, int i);

        internal static byte[] Utf(string s) => Encoding.UTF8.GetBytes(s + "\0");

        static string Text(IntPtr statement, int i)
        {
            var at = sqlite3_column_blob(statement, i);
            var bytes = new byte[sqlite3_column_bytes(statement, i)];
            if (at == IntPtr.Zero || bytes.Length == 0) return "";
            Marshal.Copy(at, bytes, 0, bytes.Length);
            return Encoding.UTF8.GetString(bytes).TrimStart('﻿');
        }

        static HashSet<long> Hidden()
        {
            var set = new HashSet<long>();
            if (File.Exists(HiddenFile))
                foreach (var line in File.ReadAllLines(HiddenFile))
                    if (long.TryParse(line, out var id)) set.Add(id);
            return set;
        }

        public static void Hide(IEnumerable<Note> notes)
        {
            var set = Hidden();
            foreach (var n in notes) set.Add(n.Id);
            Directory.CreateDirectory(Path.GetDirectoryName(HiddenFile));
            File.WriteAllLines(HiddenFile, set.OrderByDescending(i => i).Take(500).Select(i => i.ToString()));
        }

        public static List<Note> Read()
        {
            var result = new List<Note>();
            if (!File.Exists(Database) || sqlite3_open_v2(Utf(Database), out var db, 1, IntPtr.Zero) != 0) return result;
            try
            {
                sqlite3_busy_timeout(db, 500);
                var sql = "select n.Id, h.PrimaryId, n.Payload, n.ArrivalTime from Notification n join NotificationHandler h on h.RecordId = n.HandlerId where n.Type = 'toast' order by n.ArrivalTime desc limit 60";
                if (sqlite3_prepare_v2(db, Utf(sql), -1, out var q, IntPtr.Zero) != 0) return result;
                var hidden = Hidden();
                while (sqlite3_step(q) == 100)
                {
                    var id = sqlite3_column_int64(q, 0);
                    if (hidden.Contains(id)) continue;
                    var note = new Note { Id = id, App = Text(q, 1) };
                    var time = sqlite3_column_int64(q, 3);
                    note.When = time > 0 ? DateTime.FromFileTime(time) : DateTime.Now;
                    try
                    {
                        var texts = XDocument.Parse(Text(q, 2)).Descendants("text")
                            .Where(t => (string)t.Attribute("placement") != "attribution").Select(t => t.Value.Trim()).Where(t => t.Length > 0).ToList();
                        if (texts.Count == 0) continue;
                        note.Title = texts[0];
                        note.Body = string.Join("\n", texts.Skip(1));
                    }
                    catch (System.Xml.XmlException) { continue; }
                    result.Add(note);
                }
                sqlite3_finalize(q);
            }
            finally { sqlite3_close(db); }
            return result;
        }
    }
}
