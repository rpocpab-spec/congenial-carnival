using System;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.Wpf;
using Microsoft.Win32;

namespace MacSafari
{
    /// <summary>Does an extension inside WebView2 reach a native messaging host?
    /// iCloud Passwords needs exactly that.</summary>
    static class Probe
    {
        const string HostName = "com.macsafari.probe";

        [STAThread]
        static int Main(string[] args)
        {
            // Chromium starts a native host with the extension origin as the argument.
            if (args.Length > 0 && args[0].StartsWith("chrome-extension://")) return NativeHost(args);
            var outDir = Path.GetFullPath(args[0]);
            var extDir = Path.GetFullPath(args[1]);
            Directory.CreateDirectory(outDir);
            var log = Path.Combine(outDir, "log.txt");
            File.WriteAllText(log, "");
            Action<string> say = m => File.AppendAllText(log, m + "\r\n");
            var app = new Application();
            var view = new WebView2();
            var w = new Window { Width = 800, Height = 500, Content = view };
            w.Loaded += async (s, e) =>
            {
                try
                {
                    var opts = new CoreWebView2EnvironmentOptions { AreBrowserExtensionsEnabled = true };
                    var env = await CoreWebView2Environment.CreateAsync(null, Path.Combine(outDir, "..", "probe-profile"), opts);
                    await view.EnsureCoreWebView2Async(env);
                    say("runtime " + env.BrowserVersionString);
                    var ext = await view.CoreWebView2.Profile.AddBrowserExtensionAsync(extDir);
                    say("extension " + ext.Id);
                    var manifest = Path.Combine(outDir, "..", "probe-host.json");
                    var exe = typeof(Probe).Assembly.Location.Replace("\\", "\\\\");
                    File.WriteAllText(manifest, "{\"name\":\"" + HostName + "\",\"description\":\"probe\",\"path\":\"" + exe +
                        "\",\"type\":\"stdio\",\"allowed_origins\":[\"chrome-extension://" + ext.Id + "/\"]}");
                    foreach (var root in new[] { @"Software\Microsoft\Edge", @"Software\Google\Chrome" })
                        using (var k = Registry.CurrentUser.CreateSubKey(root + @"\NativeMessagingHosts\" + HostName))
                            k.SetValue("", Path.GetFullPath(manifest));
                    await Task.Delay(1000);
                    view.CoreWebView2.Navigate("chrome-extension://" + ext.Id + "/page.html");
                    var title = "";
                    for (int i = 0; i < 80; i++)
                    {
                        await Task.Delay(250);
                        title = view.CoreWebView2.DocumentTitle;
                        if (title.StartsWith("result:")) break;
                    }
                    say("title " + title);
                }
                catch (Exception ex) { say("error " + ex); }
                w.Close();
            };
            app.Run(w);
            return 0;
        }

        static int NativeHost(string[] args)
        {
            var input = Console.OpenStandardInput();
            var head = new byte[4];
            if (input.Read(head, 0, 4) != 4) return 1;
            var reply = System.Text.Encoding.UTF8.GetBytes("{\"answer\":\"host reached\"}");
            var output = Console.OpenStandardOutput();
            output.Write(BitConverter.GetBytes(reply.Length), 0, 4);
            output.Write(reply, 0, reply.Length);
            output.Flush();
            return 0;
        }
    }
}
