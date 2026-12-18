using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;  // ← ДОБАВЛЕНО для INumber<T>

namespace Tactical
{
    public class DroneFleet<T> where T : BaseDrone
    {
        private readonly List<T> _drones = new();
        public string Name { get; }

        public DroneFleet(string name) => Name = name;

        public void Add(T drone) => _drones.Add(drone);

        public int Count => _drones.Count;

        public T this[int index] => _drones[index];

        public int CountAvailable() =>
            _drones.Count(d => d.Battery > 0);

        public List<T> ReleaseAll()
        {
            var released = new List<T>(_drones);
            _drones.Clear();
            return released;
        }

        // Обобщённый метод
        public void TakeAll<U>(DroneFleet<U> other) where U : T
        {
            _drones.AddRange(other.ReleaseAll().Cast<T>());
        }
    }

    // Обобщённый метод с ограничением INumber (.NET 7+)
    public static class MathUtils
    {
        public static double BatteryPercent<T>(T current, T max) where T : INumber<T>
        {
            if (max == T.Zero)
                throw new ArgumentException("BatteryPercent: max == 0");
            
            // Преобразуем в double для вычисления
            double currentVal = double.CreateSaturating(current);
            double maxVal = double.CreateSaturating(max);
            
            return 100.0 * currentVal / maxVal;
        }
    }
}
