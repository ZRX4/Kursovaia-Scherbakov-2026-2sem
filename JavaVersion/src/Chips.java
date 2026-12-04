public final class Chips implements Comparable<Chips> 
{
    private final long amount;

    public Chips (long amount)
    {
        this.amount=amount;
    }

    public long getAmount()
    {
        return amount;
    }

    //friend
    long rawAmount()
    {
        return amount;
    }
    //

    public Chips plus(Chips other)
    {
        return new Chips (amount+other.amount);
    }

    public Chips times (int factor)
    {
        return new Chips(amount * factor);
    }


    @Override
    public boolean equals(Object o) {
        if(this == o)
        {
            return true;
        }

        if(!(o instanceof Chips other))
        {
            return false;
        }

        return amount == other.amount;
    }

    @Override
    public int hashCode() {
        return Long.hashCode(amount);
    }

    @Override
    public int compareTo(Chips other) {
        return Long.compare(amount, other.amount);
    }

    @Override
    public String toString() {
        return amount + " chips";
    }

}