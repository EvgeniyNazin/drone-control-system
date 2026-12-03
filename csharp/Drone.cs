using System;

namespace Tactical
{
    public class Drone
    {
        private const string Tag      = "drone";
        private const string BaseName = "noname";
        private const int    MaxAmmo  = 10;

        public int    Id      { get; }
        public string Name    { get; }
        public int    Ammo    { get; private set; }
        public int    Battery { get; private set; }

        public Drone(int id, string name, int ammo, int battery)
        {
            Id      = id;
            Name    = string.IsNullOrEmpty(name) ? BaseName : name;
            Ammo    = ammo;
            Battery = battery;
            Console.WriteLine($"[{Tag}] Создан: {Name} (Боекомплект: {Ammo})");
        }

        ~Drone()
        {
            Console.WriteLine($"[{Tag}] Уничтожен (GC): {Name}");
        }

        public bool Attack(Target target)
        {
            if (target == null)
            {
                Console.WriteLine($"[{Tag}] Ошибка: передан null цели.");
                return false;
            }
            if (Ammo <= 0)
            {
                Console.WriteLine($"[{Tag}] Нарушение правила: дрон \"{Name}\" не имеет боекомплекта! Атака отменена.");
                return false;
            }
            if (target.IsDestroyed)
            {
                Console.WriteLine($"[{Tag}] Правило: цель уже уничтожена, атака не требуется.");
                return false;
            }
            Ammo--;
            Console.WriteLine($"[{Tag}] Действие: дрон \"{Name}\" атакует \"{target.Name}\". Осталось боекомплекта: {Ammo}");
            target.Destroy();
            return true;
        }

        public void Recharge()
        {
            Ammo = MaxAmmo;
            Console.WriteLine($"[{Tag}] Действие: дрон \"{Name}\" перезаряжен. Боекомплект: {Ammo}");
        }

        public override string ToString() => $"{Name}: БК={Ammo}, Батарея={Battery}";
    }
}
