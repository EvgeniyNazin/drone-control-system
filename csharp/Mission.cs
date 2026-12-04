using System;
using System.Collections.Generic;

namespace Tactical
{
    public class Mission
    {
        private const string Tag      = "mission";
        private const string BaseName = "noname";

        public int    Id   { get; }
        public string Name { get; }

        // Композиция: Mission создаёт и владеет целями
        private readonly List<Target> _targets = new List<Target>();
        // Агрегация: Mission не владеет дронами, они созданы снаружи
        private readonly List<Drone> _drones = new List<Drone>();

        public Mission(int id, string name)
        {
            Id   = id;
            Name = string.IsNullOrEmpty(name) ? BaseName : name;
            Console.WriteLine($"[{Tag}] Создана: {Name}");
        }

        ~Mission()
        {
            Console.WriteLine($"[{Tag}] Уничтожена (GC): {Name} (Цели также будут собраны GC)");
            _targets.Clear();
        }

        public void AddTarget(int targetId, string targetName)
        {
            var target = new Target(targetId, targetName);
            _targets.Add(target);
        }

        public void AssignDrone(Drone drone)
        {
            if (drone == null)
            {
                Console.WriteLine($"[{Tag}] Ошибка: передан null дрона.");
                return;
            }
            _drones.Add(drone);
            Console.WriteLine($"[{Tag}] Действие: дрон \"{drone.Name}\" назначен на миссию \"{Name}\".");
        }

        public void ExecuteStrike(int targetIdx, int droneIdx)
        {
            if (targetIdx < 0 || targetIdx >= _targets.Count)
            {
                Console.WriteLine($"[{Tag}] Ошибка: индекс цели вне диапазона.");
                return;
            }
            if (droneIdx < 0 || droneIdx >= _drones.Count)
            {
                Console.WriteLine($"[{Tag}] Ошибка: индекс дрона вне диапазона.");
                return;
            }
            Console.WriteLine("--- Выполнение удара ---");
            _drones[droneIdx].Attack(_targets[targetIdx]);
            Console.WriteLine("------------------------");
        }
    }
}
