using System;

namespace Tactical
{
    public sealed class StrikeDrone : BaseDrone
    {
        private const string TypeTag = "strike";
        private const int MaxAmmo = 10;
        
        public int Ammo { get; private set; }

        public StrikeDrone(int id, string name, int battery, int ammo) 
            : base(id, name, battery)
        {
            Ammo = ammo;
            Console.WriteLine($"[{TypeTag}] Инициализация ударного дрона (БК: {Ammo}).");
        }

        // Конструктор копирования для глубокой копии
        private StrikeDrone(StrikeDrone other) 
            : base(other.Id, other.Name, other.Battery)
        {
            Ammo = other.Ammo;
        }

        public override BaseDrone DeepCopy()
        {
            return new StrikeDrone(this);
        }

        // Метод для демонстрации глубокой копии
        public void RechargeAmmo(int amount)
        {
            Ammo = Math.Min(MaxAmmo, Ammo + amount);
            Console.WriteLine($"[{TypeTag}] Действие: дрон \"{Name}\" перезаряжен. БК: {Ammo}");
        }

        public override bool ExecuteTask(Target target)
        {
            if (Ammo <= 0)
            {
                Console.WriteLine($"[{TypeTag}] Нарушение правила: нет боекомплекта! Атака отменена.");
                return false;
            }
            if (Battery <= 0)
            {
                Console.WriteLine($"[{TypeTag}] Ошибка: батарея разряжена!");
                return false;
            }

            Ammo--;
            Battery--;
            Console.WriteLine($"[{TypeTag}] Действие: дрон \"{Name}\" атакует \"{target.Name}\". Осталось БК: {Ammo}.");
            target.Destroy();
            return true;
        }

        public override string Describe()
        {
            return base.Describe() + $", Тип: Ударный, БК: {Ammo}";
        }
    }
}
