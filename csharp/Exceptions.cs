using System;

namespace Tactical
{
    public class NoAmmoException : Exception
    {
        public NoAmmoException(string droneName)
            : base($"Дрон \"{droneName}\" не имеет боекомплекта")
        {
        }
    }

    public class LowBatteryException : Exception
    {
        public LowBatteryException(string droneName)
            : base($"Дрон \"{droneName}\" имеет разряженную батарею")
        {
        }
    }

    public class TargetAlreadyDestroyedException : Exception
    {
        public TargetAlreadyDestroyedException(string targetName)
            : base($"Цель \"{targetName}\" уже уничтожена")
        {
        }
    }
}
