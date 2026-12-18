using System;

namespace Tactical
{
    public readonly struct Rubles : IEquatable<Rubles>, IComparable<Rubles>
    {
        public long Kopecks { get; }

        public Rubles(long kopecks) => Kopecks = kopecks;

        public Rubles(long rubles, int kopecks = 0) => Kopecks = rubles * 100 + kopecks;

        public static Rubles operator +(Rubles left, Rubles right) =>
            new(left.Kopecks + right.Kopecks);

        public static Rubles operator -(Rubles left, Rubles right) =>
            new(left.Kopecks - right.Kopecks);

        public static Rubles operator *(Rubles price, int count) =>
            new(price.Kopecks * count);

        public static bool operator ==(Rubles left, Rubles right) =>
            left.Kopecks == right.Kopecks;

        public static bool operator !=(Rubles left, Rubles right) =>
            !(left == right);

        public static bool operator <(Rubles left, Rubles right) =>
            left.Kopecks < right.Kopecks;

        public static bool operator >(Rubles left, Rubles right) =>
            left.Kopecks > right.Kopecks;

        public bool Equals(Rubles other) => this == other;
        public override bool Equals(object? obj) => obj is Rubles other && Equals(other);
        public override int GetHashCode() => Kopecks.GetHashCode();
        public int CompareTo(Rubles other) => Kopecks.CompareTo(other.Kopecks);

        public override string ToString() =>
            $"{Kopecks / 100},{Kopecks % 100:D2} руб.";
    }
}
