using System;

namespace Tactical
{
    public enum ServiceCategory { Standard = 0, Allied = 1, Warranty = 2 }

    public static class RepairRates
    {
        // Массив фиксированного размера — аналог std::array
        public static readonly Rubles[] Rate = { new(10, 0), new(5, 0), new(0, 0) };

        public static Rubles For(ServiceCategory category) => Rate[(int)category];

        // ReadOnlySpan — аналог std::span: окно на массив без копии
        public static Rubles Total(ReadOnlySpan<Rubles> amounts)
        {
            var sum = new Rubles(0, 0);
            foreach (var amount in amounts) { sum += amount; }
            return sum;
        }
    }
}
