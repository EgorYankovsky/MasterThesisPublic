using System.Windows.Media.Media3D;

namespace Desktop.ViewModels.InputViewModels;

public record AreaXYZ(int X0, int X1, int Y0, int Y1, int Z0, int Z1, double Mu, double Gamma, double Sigma);

public record Border3D(int BorderType, int BorderFormula, int X0, int Xk, int Y0, int Yk, int Z0, int Zk);

public record PointXYZ(double X, double Y, double Z);

public class AnomalyFieldViewModel(int LinesAmountX, int LinesAmountY, int LinesAmountZ
                                , List<PointXYZ> Points
                                , List<(int, double)> DelimetersX, List<(int, double)> DelimetersY, List<(int, double)> DelimetersZ
                                , List<AreaXYZ> Areas, List<Border3D> Borders)
{
    private int _linesAmountX = LinesAmountX;
    private int _linesAmountY = LinesAmountY;
    private int _linesAmountZ = LinesAmountZ;

    private List<PointXYZ> _points = Points;

    private List<(int, double)> _delimetersX = DelimetersX;
    private List<(int, double)> _delimetersY = DelimetersY;
    private List<(int, double)> _delimetersZ = DelimetersZ;

    private List<AreaXYZ> _areas = Areas;
    private List<Border3D> _borders = Borders;

    public int LinesAmountX
    {
        get => _linesAmountX;
        set => _linesAmountX = value;
    }

    public int LinesAmountY
    {
        get => _linesAmountY;
        set => _linesAmountY = value;
    }

    public int LinesAmountZ
    {
        get => _linesAmountZ;
        set => _linesAmountZ = value;
    }

    public List<PointXYZ> Points
    {
        get => _points;
        set => _points = value;
    }

    public List<(int, double)> DelimetersX
    {
        get => _delimetersX; 
        set => _delimetersX = value;    // OnPropertyChanged(); ??
    }

    public List<(int, double)> DelimetersY
    {
        get => _delimetersY; 
        set => _delimetersY = value;    // OnPropertyChanged(); ??
    }

    public List<(int, double)> DelimetersZ
    {
        get => _delimetersZ; 
        set => _delimetersZ = value;    // OnPropertyChanged(); ??
    }

    public List<AreaXYZ> Areas
    {
        get => _areas;
        set => _areas = value;
    }

    public List<Border3D> Borders
    {
        get => _borders;
        set => _borders = value;
    }
}