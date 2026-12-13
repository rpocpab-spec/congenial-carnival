using System;
using System.IO;
using System.Linq;

namespace MacExplorer
{
    /// <summary>
    /// Имена дисков как в Catalina: системный — «Macintosh HD», второй встроенный — «Macintosh HD - Data».
    /// Метки дисков в самой Windows не меняются. Съёмные и сетевые диски называются по своей метке.
    /// </summary>
    static class Volumes
    {
        static bool IsRoot(string path) => path != null && path.Length >= 2 && path.Length <= 3 && path[1] == ':';

        /// <summary>Имя диска, если путь — его корень; иначе null.</summary>
        public static string Name(string path)
        {
            if (!IsRoot(path)) return null;
            var letter = char.ToUpperInvariant(path[0]) + ":";
            var system = Path.GetPathRoot(Environment.GetFolderPath(Environment.SpecialFolder.Windows)).TrimEnd('\\').ToUpperInvariant();
            if (letter == system) return "Macintosh HD";
            try
            {
                var drive = new DriveInfo(letter);
                if (drive.DriveType == DriveType.Fixed)
                {
                    var second = DriveInfo.GetDrives().FirstOrDefault(d => d.DriveType == DriveType.Fixed && d.Name.TrimEnd('\\').ToUpperInvariant() != system);
                    var first = second == null || second.Name.TrimEnd('\\').ToUpperInvariant() == letter;
                    return first ? "Macintosh HD - Data" : "Macintosh HD - Data (" + letter + ")";
                }
                if (drive.VolumeLabel.Length > 0) return drive.VolumeLabel;
            }
            catch (Exception) { }
            return "Диск (" + letter + ")";
        }
    }
}
