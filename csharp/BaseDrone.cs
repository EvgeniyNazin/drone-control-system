using System;
using System.Collections.Generic;

namespace Tactical
{
    public abstract class BaseDrone : IComparable<BaseDrone>
    {
        private const string Tag = "drone";

        private static int _createdCount;
        public static int CreatedCount => _createdCount;

        public int Id { get; }
        public string Name { get; }
        public int Battery { get; protected set; }

        protected BaseDrone(int id, string name, int battery)
        {
            Id = id;
            Name = name;
            Battery = battery;
            _createdCount++;
            Console.WriteLine($"[{Tag}] Создан: {Name} (Батарея: {Battery})");
        }

        public void Recharge(int amount)
        {
            Battery += amount;
            Console.WriteLine($"[{Tag}] Действие: дрон \"{Name}\" заряжен. Батарея: {Battery}");
        }

        // Невиртуальный метод — раннее связывание (в наследниках скрыт через new)
        public string GetKind() => "Базовый дрон";

        public abstract bool ExecuteTask(Target target);
        public virtual string Describe() => $"{Name}[ID:{Id}]";
        public abstract BaseDrone DeepCopy();

        // Вывод объекта: Console.WriteLine(drone) вызовет Describe()
        public override string ToString() => Describe();

        // Перегрузка методов поиска: по имени и по ID
        public static BaseDrone? FindDrone(IEnumerable<BaseDrone> fleet, string name)
        {
            foreach (var drone in fleet)
            {
                if (drone.Name == name) return drone;
            }
            return null;
        }

        public static BaseDrone? FindDrone(IEnumerable<BaseDrone> fleet, int id)
        {
            foreach (var drone in fleet)
            {
                if (drone.Id == id) return drone;
            }
            return null;
        }

        public override bool Equals(object? obj)
        {
            if (obj is BaseDrone other)
            {
                return Id == other.Id && Name == other.Name;
            }
            return false;
        }

        public override int GetHashCode() => HashCode.Combine(Id, Name);

        // IComparable — сортировка по имени
        public int CompareTo(BaseDrone? other)
        {
            if (other is null) return 1;
            return string.Compare(Name, other.Name, StringComparison.Ordinal);
        }
    }
}
