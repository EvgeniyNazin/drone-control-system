using System;

namespace Tactical
{
    public sealed class ScoutDrone : BaseDrone
    {
        private const string TypeTag = "scout";

        public ScoutDrone(int id, string name, int battery) 
            : base(id, name, battery)
        {
            Console.WriteLine($"[{TypeTag}] Инициализация разведчика.");
        }

        // Конструктор копирования для глубокой копии
        private ScoutDrone(ScoutDrone other) 
            : base(other.Id, other.Name, other.Battery)
        {
        }

        public override BaseDrone DeepCopy()
        {
            return new ScoutDrone(this);
        }

        public override bool ExecuteTask(Target target)
        {
            if (Battery <= 0)
            {
                Console.WriteLine($"[{TypeTag}] Ошибка: батарея разряжена!");
                return false;
            }

            Battery--;
            Console.WriteLine($"[{TypeTag}] Действие: разведчик \"{Name}\" обнаружил цель \"{target.Name}\".");
            return true;
        }

        public override string Describe()
        {
            return base.Describe() + ", Тип: Разведчик";
        }
    }
}
