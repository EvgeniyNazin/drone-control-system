namespace Tactical
{
    public sealed class PrecisionAttackStrategy : IAttackStrategy
    {
        public string Execute(int ammo, int battery)
        {
            return $"Точечная атака (БК: {ammo}, батарея: {battery})";
        }

        public string GetName() => "Точечная";
    }
}
