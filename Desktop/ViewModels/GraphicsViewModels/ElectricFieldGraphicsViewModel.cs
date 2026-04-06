using System.Windows.Input;
using Desktop.Core;
using OxyPlot;
using OxyPlot.Series;
using OxyPlot.Wpf;

namespace Desktop.ViewModels.GraphicsViewModels;

public class ElectricFieldGraphicsViewModel : ObservableObject
{

    private PlotModel _syntheticModel;
    private PlotModel _realModel;
    private PlotModel _syntheticRealModel;

    public PlotModel SyntheticModel
    {
        get => _syntheticModel;
        private set
        {
            _syntheticModel = value;
            OnPropertyChanged();    // ??? 
        }
    }

    public PlotModel RealModel
    {
        get => _realModel;
        private set
        {
            _realModel = value;
            OnPropertyChanged();    // ??? 
        }
    }

    public PlotModel SyntheticRealModel
    {
        get => _syntheticRealModel;
        private set
        {
            _syntheticRealModel = value;
            OnPropertyChanged();    // ??? 
        }
    }

    public ICommand SyntheticToPng { get; set; }

    public IList<DataPoint> SyntheticPoints { get; private set; }
    public IList<DataPoint> RealPoints { get; private set; }
    
    public ElectricFieldGraphicsViewModel()
    {
        _syntheticModel = new PlotModel 
        {   
            Title = "Synthetic data. ",
            Background = OxyColor.FromRgb(255, 255, 255)
        };
        
        _realModel = new PlotModel { Title = "Real data. "};
        _syntheticRealModel = new PlotModel { Title = "Synthetic real data. "};
        
        SyntheticPoints = [ new(0, 4), new(10, 13), new(20, 15),
                            new(30, 16), new(40, 12), new(50, 12)];
        
        RealPoints = [ new(0, 4.1), new(10, 12.3), new(20, 15.1),
                            new(30, 15.4), new(40, 11.3), new(50, 12.1)];
        
        var syntheticSeries = new LineSeries
        {
            Title = "Synthetic series.",
            Color = OxyColors.Peru
        };
        
        var syntheticSeriesCopy = new LineSeries
        {
            Title = "Synthetic series.",
            Color = OxyColors.Peru
        };
        
        var realSeries = new LineSeries
        {
            Title = "Real series.",
            Color = OxyColors.Cyan
        };
        
        
        var realSeriesCopy = new LineSeries
        {
            Title = "Real series.",
            Color = OxyColors.Cyan
        };
        
        foreach (var point in SyntheticPoints)
        {
            syntheticSeries.Points.Add(point);
        }
        
        foreach (var point in RealPoints)
        {
            realSeries.Points.Add(point);
        }
        
        foreach (var point in SyntheticPoints)
        {
            syntheticSeriesCopy.Points.Add(point);
        }
        
        foreach (var point in RealPoints)
        {
            realSeriesCopy.Points.Add(point);
        }

        _syntheticModel.Series.Add(syntheticSeries);
        _realModel.Series.Add(realSeries);
 
        _syntheticRealModel.Series.Add(syntheticSeriesCopy);
        _syntheticRealModel.Series.Add(realSeriesCopy);

        SyntheticToPng = new RelayCommand(o =>
        {
            string fileName = "C:\\Users\\USER\\Desktop\\TestWPF\\TestPhoto.png";
            var pngExporter = new PngExporter { Width = 600, Height = 400 };
            pngExporter.ExportToFile(_syntheticModel, fileName);

        }); 
    }
}