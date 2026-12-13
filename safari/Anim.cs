using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Animation;

namespace MacSafari
{
    /// <summary>Пружина Core Animation (масса, жёсткость, затухание): значения взяты из кода Safari.</summary>
    sealed class Spring : EasingFunctionBase
    {
        readonly double mass, stiffness, damping, duration;
        public Spring(double mass, double stiffness, double damping, double duration)
        {
            this.mass = mass; this.stiffness = stiffness; this.damping = damping; this.duration = duration;
            EasingMode = EasingMode.EaseIn; // тогда EaseInCore — это сама кривая
        }

        double X(double t)
        {
            double w = Math.Sqrt(stiffness / mass), z = damping / (2 * Math.Sqrt(stiffness * mass));
            if (z < 0.999)
            {
                var d = w * Math.Sqrt(1 - z * z);
                return 1 - Math.Exp(-z * w * t) * (Math.Cos(d * t) + z * w / d * Math.Sin(d * t));
            }
            if (z <= 1.001) return 1 - Math.Exp(-w * t) * (1 + w * t);
            double s = Math.Sqrt(z * z - 1), r1 = -w * (z - s), r2 = -w * (z + s);
            return 1 - (r2 * Math.Exp(r1 * t) - r1 * Math.Exp(r2 * t)) / (r2 - r1);
        }

        protected override double EaseInCore(double t) => X(t * duration) / X(duration);
        protected override Freezable CreateInstanceCore() => new Spring(mass, stiffness, damping, duration);
    }

    static class Anim
    {
        public static readonly IEasingFunction InOut = new SineEase { EasingMode = EasingMode.EaseInOut };
        public static readonly IEasingFunction Out = new CubicEase { EasingMode = EasingMode.EaseOut };

        /// <summary>Плавно ведёт свойство к значению; в конце значение становится обычным, без «залипшей» анимации.</summary>
        public static void To(UIElement e, DependencyProperty p, double to, double seconds, IEasingFunction ease = null, Action done = null, double? from = null)
        {
            // уже едет туда же — не перезапускаем, иначе движение дёргается при каждом обновлении
            if (from == null && done == null && to.Equals(e.GetAnimationBaseValue(p))) return;
            var start = from ?? (double)e.GetValue(p);
            if (double.IsNaN(start)) start = to;
            var a = new DoubleAnimation(start, to, TimeSpan.FromSeconds(seconds)) { EasingFunction = ease ?? InOut };
            e.SetValue(p, to);
            a.FillBehavior = FillBehavior.Stop;
            if (done != null) a.Completed += (s, x) => done();
            e.BeginAnimation(p, a, HandoffBehavior.SnapshotAndReplace);
        }

        public static void Set(UIElement e, DependencyProperty p, double v)
        {
            e.BeginAnimation(p, null);
            e.SetValue(p, v);
        }

        public static void FadeIn(UIElement e, double seconds = 0.16) => To(e, UIElement.OpacityProperty, 1, seconds, null, null, 0);

        public static void To(Animatable a, DependencyProperty p, double to, double seconds, IEasingFunction ease = null, double? from = null)
        {
            var start = from ?? (double)a.GetValue(p);
            a.SetValue(p, to);
            a.BeginAnimation(p, new DoubleAnimation(start, to, TimeSpan.FromSeconds(seconds)) { EasingFunction = ease ?? InOut, FillBehavior = FillBehavior.Stop });
        }

        /// <summary>Появление всплывающего: лёгкое увеличение из точки под кнопкой.</summary>
        public static void Appear(FrameworkElement e, double seconds = 0.15, double originX = 0.5)
        {
            var s = new ScaleTransform(1, 1);
            e.RenderTransform = s;
            e.RenderTransformOrigin = new Point(originX, 0);
            To(s, ScaleTransform.ScaleXProperty, 1, seconds, Out, 0.96);
            To(s, ScaleTransform.ScaleYProperty, 1, seconds, Out, 0.96);
            FadeIn(e, seconds);
        }
    }
}
