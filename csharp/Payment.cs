using System;

namespace Tactical
{
    public abstract record Payment;
    public sealed record Cash(Rubles Amount) : Payment;
    public sealed record Card(Rubles Amount, string LastDigits) : Payment;
    public sealed record Waiver(string Reason) : Payment;

    public static class PaymentFormatter
    {
        public static string Describe(Payment payment) => payment switch
        {
            Cash cash     => $"наличными {cash.Amount}",
            Card card     => $"картой *{card.LastDigits} {card.Amount}",
            Waiver waiver => $"списан: {waiver.Reason}",
            _ => throw new ArgumentOutOfRangeException(nameof(payment))
        };
    }
}
