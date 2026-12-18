using System.Collections.Generic;
using System.Linq;

namespace Tactical
{
    public sealed class SortieRegistry
    {
        private readonly int _graceDamage = 3;
        private readonly List<Sortie> _sorties = new();

        public void Add(Sortie sortie) => _sorties.Add(sortie);

        // Лямбда захватывает this (поле _graceDamage)
        public int CountDamaged() => _sorties.Count(s => s.Damage > _graceDamage);
    }
}
