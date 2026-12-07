public final class Percent 
{
    private Percent()
    {
    }

    public static <T extends Number> double percent(T part, T whole) {
        if(whole.doubleValue() == 0)
        {
            throw new IllegalArgumentException("Percent: whole == 0");
        }

        else
        {
            return 100.0*part.doubleValue()/whole.doubleValue();
        }

    }
}
