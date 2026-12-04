using System;

namespace Tactical
{
    public enum Status
    {
        Active = 0,
        Destroyed = 1
    }

    public class Target
    {
        private const string Tag      = "target";
        private const string BaseName = "noname";

        public int     Id     { get; }
        public string  Name   { get; }
        public Status  Status { get; private set; }

        public Target(int id, string name)
        {
            Id     = id;
            Name   = string.IsNullOrEmpty(name) ? BaseName : name;
            Status = Status.Active;
            Console.WriteLine($"[{Tag}] Создана: {Name}");
        }

        ~Target()
        {
            Console.WriteLine($"[{Tag}] Уничтожена (GC): {Name}");
        }

        public bool IsDestroyed => Status == Status.Destroyed;

        public void Destroy()
        {
            if (Status == Status.Destroyed)
            {
                Console.WriteLine($"[{Tag}] Правило: цель \"{Name}\" уже уничтожена.");
                return;
            }
            Status = Status.Destroyed;
            Console.WriteLine($"[{Tag}] Действие: цель \"{Name}\" уничтожена.");
        }

        public override string ToString() => $"{Name}: {Status}";
    }
}
