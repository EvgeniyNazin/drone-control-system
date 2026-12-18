namespace Tactical
{
    public sealed class StandardAttackStrategy : IAttackStrategy
    {
        public string Execute(int ammo, int battery)
        {
            return $"Стандартная атака (БК: {ammo})";
        }

        public string GetName() => "Стандартная";
    }
}
