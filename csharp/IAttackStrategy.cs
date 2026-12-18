namespace Tactical
{
    public interface IAttackStrategy
    {
        string Execute(int ammo, int battery);
        string GetName();
    }
}
