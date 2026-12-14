using System;
using System.Collections.Generic;
using System.Globalization;
using System.Net;
using System.Text;
using System.Threading.Tasks;
using System.Web.Script.Serialization;

namespace MacExplorer
{
    sealed class Hour { public DateTime At; public int Degrees, Code, Chance; public bool Day; }
    sealed class Forecast
    {
        public string City;
        public DateTime Taken;
        public int Degrees, Code;
        public bool Day;
        public List<Hour> Hours = new List<Hour>();

        /// <summary>Имя значка из прошивки по коду погоды WMO.</summary>
        public static string Icon(int code, bool day)
        {
            var kind =
                code == 0 || code == 1 ? "clear" : code == 2 ? "partly" : code == 3 ? "cloudy" : code == 45 || code == 48 ? "fog" :
                code >= 51 && code <= 55 ? "drizzle" : code == 56 || code == 57 || code == 66 || code == 67 ? "sleet" :
                code == 65 || code == 82 ? "heavy" : code == 61 || code == 63 ? "rain" : code >= 71 && code <= 77 || code == 85 || code == 86 ? "snow" :
                code == 80 || code == 81 ? "showers" : code >= 95 ? "storm" : "cloudy";
            return "wx_" + kind + (day ? "" : "n");
        }
    }

    /// <summary>Погода для виджета: open-meteo.com, без ключа. Город — из часового пояса Windows.</summary>
    static class Weather
    {
        internal static Forecast Latest;
        internal static bool Offline;   // проверка подставляет свои данные
        static DateTime asked;
        static bool busy;

        public static void Refresh(string city, Action done)
        {
            if (Offline || busy || DateTime.Now - asked < TimeSpan.FromMinutes(Latest == null ? 1 : 15)) return;
            busy = true;
            asked = DateTime.Now;
            Task.Run(() =>
            {
                try { Latest = Load(city); done(); }
                catch (Exception) { }
                finally { busy = false; }
            });
        }

        static Dictionary<string, object> Get(string url)
        {
            ServicePointManager.SecurityProtocol |= SecurityProtocolType.Tls12;
            using var web = new WebClient { Encoding = Encoding.UTF8 };
            return new JavaScriptSerializer().Deserialize<Dictionary<string, object>>(web.DownloadString(url));
        }

        static Forecast Load(string city)
        {
            var found = (System.Collections.ArrayList)Get("https://geocoding-api.open-meteo.com/v1/search?count=1&language=ru&name=" + Uri.EscapeDataString(city))["results"];
            var place = (Dictionary<string, object>)found[0];
            string N(object o) => Convert.ToDouble(o).ToString(CultureInfo.InvariantCulture);
            return Parse(city, Get("https://api.open-meteo.com/v1/forecast?latitude=" + N(place["latitude"]) + "&longitude=" + N(place["longitude"]) +
                "&current=temperature_2m,weather_code,is_day&hourly=temperature_2m,weather_code,precipitation_probability,is_day&forecast_days=2&timezone=auto"));
        }

        static Forecast Parse(string city, Dictionary<string, object> root)
        {
            var now = (Dictionary<string, object>)root["current"];
            var hourly = (Dictionary<string, object>)root["hourly"];
            System.Collections.ArrayList L(string key) => (System.Collections.ArrayList)hourly[key];
            int I(object o) => o == null ? 0 : (int)Math.Round(Convert.ToDouble(o, CultureInfo.InvariantCulture));
            var f = new Forecast { City = city, Taken = DateTime.Now, Degrees = I(now["temperature_2m"]), Code = I(now["weather_code"]), Day = I(now["is_day"]) == 1 };
            var from = DateTime.Parse((string)now["time"], CultureInfo.InvariantCulture);
            var times = L("time");
            for (int i = 0; i < times.Count; i++)
            {
                var at = DateTime.Parse((string)times[i], CultureInfo.InvariantCulture);
                if (at <= from) continue;
                f.Hours.Add(new Hour { At = at, Degrees = I(L("temperature_2m")[i]), Code = I(L("weather_code")[i]), Chance = I(L("precipitation_probability")[i]), Day = I(L("is_day")[i]) == 1 });
                if (f.Hours.Count == 6) break;
            }
            return f;
        }
    }
}
