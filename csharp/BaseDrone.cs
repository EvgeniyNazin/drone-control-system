using System;

namespace Tactical
{
    public abstract class BaseDrone
    {
        private const string Tag = "drone";
        
        // Статический счётчик созданных дронов
        private static int _createdCount = 0;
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

        public abstract bool ExecuteTask(Target target);

        public virtual string Describe()
        {
            return $"{Name}[ID:{Id}]";
        }

        // Поверхностная копия — делит вложенные объекты
        public BaseDrone ShallowCopy()
        {
            return (BaseDrone)MemberwiseClone();
        }

        // Глубокая копия — переопределяется в наследниках
        public abstract BaseDrone DeepCopy();

        public override bool Equals(object? obj)
        {
            if (obj is BaseDrone other)
            {
                return Id == other.Id && Name == other.Name;
            }
            return false;
        }

        public override int GetHashCode()
        {
            return HashCode.Combine(Id, Name);
        }
    }
}
