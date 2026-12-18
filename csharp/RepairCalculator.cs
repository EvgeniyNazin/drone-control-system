using System;

namespace Tactical
{
    public sealed class RepairCalculator
    {
        public Func<int, Rubles> Policy { get; set; }
        public RepairCalculator(Func<int, Rubles> policy) => Policy = policy;
        public Rubles CostFor(int damage) => Policy(damage);
    }
}
