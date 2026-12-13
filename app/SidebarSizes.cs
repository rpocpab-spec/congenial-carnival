using System.Linq;
using System.Windows;
using System.Windows.Controls;

namespace MacExplorer
{
    /// <summary>
    /// Три размера боковой панели из Catalina (настройка «Размер значков бокового меню»).
    /// Числа взяты из AppKit 10.15: высота строки, значок, шрифт и промежуток между значком и названием.
    /// </summary>
    public partial class MainWindow
    {
        internal static readonly (string Title, double Row, double Icon, double Font, double Gap)[] SidebarSizes =
        {
            ("Мелкий", 22, 16, 11, 4),
            ("Средний", 24, 18, 13, 4),
            ("Крупный", 32, 24, 15, 8),
        };

        internal int SidebarSizeNow => settings.SidebarSize;

        internal void SetSidebarSize(int size)
        {
            foreach (var w in Application.Current.Windows.OfType<MainWindow>().ToList())
            {
                w.settings.SidebarSize = size;
                w.BuildSidebar();
            }
            settings.Save();
        }

        MenuItem SidebarSizeMenu()
        {
            var m = new MenuItem { Header = "Размер значков бокового меню" };
            for (int i = 0; i < SidebarSizes.Length; i++)
            {
                int size = i;
                m.Items.Add(Entry(SidebarSizes[i].Title, () => SetSidebarSize(size), null, settings.SidebarSize == i));
            }
            return m;
        }
    }
}
