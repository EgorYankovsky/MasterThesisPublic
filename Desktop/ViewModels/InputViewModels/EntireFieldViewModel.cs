namespace Desktop.ViewModels.InputViewModels;

public record AreaRZ(int R0, int R1, int Z0, int Z1, double Mu, double Gamma, double Sigma);
public record Border2D(int BorderType, int BorderFormula, int R0, int Rk, int Z0, int Zk);

public class EntireFieldViewModel(double[] NodesR, double[] NodesZ
                                , List<(int, double)> DelimetersR, List<(int, double)> DelimetersZ
                                , List<AreaRZ> Areas, List<Border2D> Borders)
{
    private double[] _nodesR = NodesR;

    private double[] _nodesZ = NodesZ;

    private List<(int, double)> _delimetersR = DelimetersR;
    private List<(int, double)> _delimetersZ = DelimetersZ;

    private List<AreaRZ> _areas = Areas;
    private List<Border2D> _borders = Borders;

    public double[] NodesR
    {
        get => _nodesR; 
        set => _nodesR = value;    // OnPropertyChanged(); ??
    }

    public double[] NodesZ
    {
        get => _nodesZ; 
        set => _nodesZ = value;    // OnPropertyChanged(); ??
    }

    public List<(int, double)> DelimetersR
    {
        get => _delimetersR; 
        set => _delimetersR = value;    // OnPropertyChanged(); ??
    }

    public List<(int, double)> DelimetersZ
    {
        get => _delimetersZ; 
        set => _delimetersZ = value;    // OnPropertyChanged(); ??
    }

    public List<AreaRZ> Areas
    {
        get => _areas;
        set => _areas = value;
    }

    public List<Border2D> Borders
    {
        get => _borders;
        set => _borders = value;
    }
}