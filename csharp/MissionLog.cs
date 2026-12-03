using System;

namespace Tactical
{
    public sealed class MissionLog : IDisposable
    {
        private readonly string _title;
        private bool _disposed;

        public MissionLog(string title)
        {
            _title = title;
            Console.WriteLine($"[+] Журнал открыт: {_title}");
        }

        public void Write(string line)
        {
            if (_disposed)
            {
                Console.WriteLine($"[!] Журнал уже закрыт: {_title}");
                return;
            }
            Console.WriteLine($"  {line}");
        }

        public void Dispose()
        {
            if (!_disposed)
            {
                Console.WriteLine($"[-] Журнал закрыт: {_title}");
                _disposed = true;
            }
        }
    }
}
