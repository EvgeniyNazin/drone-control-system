using System;
using System.Collections.Generic;

namespace Tactical
{
    public class Mission
    {
        private const string Tag = "mission";
        
        public int Id { get; }
        public string Name { get; }

        private readonly List<Target> _targets = new();
        private readonly List<BaseDrone> _drones = new();

        public Mission(int id, string name)
        {
            Id = id;
            Name = name;
            Console.WriteLine($"[{Tag}] Создана: {Name}");
        }

        public void AddTarget(int targetId, string targetName)
        {
            _targets.Add(new Target(targetId, targetName));
        }

        public void AssignDrone(BaseDrone drone)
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

            Console.WriteLine("--- Выполнение задачи ---");
            try
            {
                _drones[droneIdx].ExecuteTask(_targets[targetIdx]);
            }
            catch (NoAmmoException e)
            {
                Console.WriteLine($"[{Tag}] Исключение: {e.Message}");
            }
            catch (LowBatteryException e)
            {
                Console.WriteLine($"[{Tag}] Исключение: {e.Message}");
            }
            catch (TargetAlreadyDestroyedException e)
            {
                Console.WriteLine($"[{Tag}] Исключение: {e.Message}");
            }
            catch (Exception e)
            {
                Console.WriteLine($"[{Tag}] Неожиданная ошибка: {e.Message}");
            }
            finally
            {
                Console.WriteLine($"[{Tag}] Завершена попытка удара по цели {_targets[targetIdx].Name}");
            }
            Console.WriteLine("------------------------");
        }
    }
}
