namespace Tactical
{
    public interface IRepairable
    {
        void Repair();
        bool NeedsRepair();
        string GetRepairStatus();
    }
}
