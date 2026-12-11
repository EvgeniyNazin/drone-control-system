using System;

namespace Tactical
{
    public sealed class StrikeDrone : BaseDrone, IRepairable
    {
        private const string TypeTag = "strike";
        private const int MaxAmmo = 10;
        private const int MinBatteryForRepair = 20;
        
        public int Ammo { get; private set; }
        private IAttackStrategy _attackStrategy;

        public StrikeDrone(int id, string name, int battery, int ammo, IAttackStrategy? strategy = null) 
            : base(id, name, battery)
        {
            Ammo = ammo;
            _attackStrategy = strategy ?? new StandardAttackStrategy();
            Console.WriteLine($"[{TypeTag}] Инициализация ударного дрона (БК: {Ammo}, стратегия: {_attackStrategy.GetName()}).");
        }

        private StrikeDrone(StrikeDrone other) 
            : base(other.Id, other.Name, other.Battery)
        {
            Ammo = other.Ammo;
            _attackStrategy = new StandardAttackStrategy();
        }

        public override BaseDrone DeepCopy() => new StrikeDrone(this);

        public new string GetKind() => "Ударный";

        public void SetAttackStrategy(IAttackStrategy strategy)
        {
            _attackStrategy = strategy;
            Console.WriteLine($"[{TypeTag}] Дрон \"{Name}\" переключён на стратегию: {_attackStrategy.GetName()}");
        }

        public string GetAttackStrategyName() => _attackStrategy.GetName();

        public void Repair()
        {
            Ammo = MaxAmmo;
            Battery = 100;
            Console.WriteLine($"[{TypeTag}] Дрон \"{Name}\" полностью отремонтирован. БК: {Ammo}, Батарея: {Battery}");
        }

        public bool NeedsRepair() => Battery < MinBatteryForRepair || Ammo <= 0;

        public string GetRepairStatus() => 
            $"{Name}: батарея {Battery}/100, БК: {Ammo}{(NeedsRepair() ? " [ТРЕБУЕТ РЕМОНТА]" : "")}";

        public override bool ExecuteTask(Target target)
        {
            if (Ammo <= 0) throw new NoAmmoException(Name);
            if (Battery <= 0) throw new LowBatteryException(Name);
            if (target.IsDestroyed) throw new TargetAlreadyDestroyedException(target.Name);

            Ammo--;
            Battery--;
            Console.WriteLine($"[{TypeTag}] {_attackStrategy.Execute(Ammo, Battery)} -> цель \"{target.Name}\"");
            target.Destroy();
            return true;
        }

        public override string Describe() => 
            base.Describe() + $", Тип: Ударный, БК: {Ammo}, Стратегия: {GetAttackStrategyName()}";
    }
}
