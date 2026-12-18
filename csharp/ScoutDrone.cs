using System;

namespace Tactical
{
    public sealed class ScoutDrone : BaseDrone, IRepairable
    {
        private const string TypeTag = "scout";
        private const int MinBatteryForRepair = 20;

        public ScoutDrone(int id, string name, int battery) 
            : base(id, name, battery)
        {
            Console.WriteLine($"[{TypeTag}] Инициализация разведчика.");
        }

        private ScoutDrone(ScoutDrone other) 
            : base(other.Id, other.Name, other.Battery)
        {
        }

        public override BaseDrone DeepCopy() => new ScoutDrone(this);

        // Скрытие метода базового класса (раннее связывание)
        public new string GetKind() => "Разведчик";

        public void Repair()
        {
            if (Battery >= 100)
            {
                Console.WriteLine($"[{TypeTag}] Дрон \"{Name}\" не нуждается в ремонте.");
                return;
            }
            Battery = 100;
            Console.WriteLine($"[{TypeTag}] Дрон \"{Name}\" отремонтирован. Батарея: {Battery}");
        }

        public bool NeedsRepair() => Battery < MinBatteryForRepair;

        public string GetRepairStatus() => 
            $"{Name}: батарея {Battery}/100{(NeedsRepair() ? " [ТРЕБУЕТ РЕМОНТА]" : "")}";

        public override bool ExecuteTask(Target target)
        {
            if (Battery <= 0)
            {
                throw new LowBatteryException(Name);
            }

            Battery--;
            Console.WriteLine($"[{TypeTag}] Действие: разведчик \"{Name}\" обнаружил цель \"{target.Name}\".");
            return true;
        }

        public override string Describe() => base.Describe() + ", Тип: Разведчик";
    }
}
