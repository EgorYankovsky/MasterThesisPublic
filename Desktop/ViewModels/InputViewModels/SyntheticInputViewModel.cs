namespace Desktop.ViewModels.InputViewModels;

public class SyntheticInputViewModel
{
    private int _linesAboveX;
    public int LinesAboveX
    {
        get => _linesAboveX;
        set => _linesAboveX = value;
    }
    
    private int _linesAboveY;
    public int LinesAboveY
    {
        get => _linesAboveY;
        set => _linesAboveY = value;
    }

    private int _linesAboveZ;
    public int LinesAboveZ
    {
        get => _linesAboveZ;
        set => _linesAboveZ = value;
    }

    public SyntheticInputViewModel()
    {
    }
}