using System.Windows.Input;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Desktop.Core.Interfaces;
using Desktop.Core.Services;
using OxyPlot;
using OxyPlot.Series;
using OxyPlot.Wpf;

namespace Desktop.ViewModels.GraphicsViewModels;

public partial class ElectricFieldGraphicsViewModel : ObservableObject
{
    private const string _mockFileName = "C:\\Users\\USER\\Desktop\\TestWPF\\TestPhoto.png";

    private readonly ISaveService _saveService;

    [ObservableProperty] private PlotModel _syntheticModel;
    [ObservableProperty] private PlotModel _realModel;
    [ObservableProperty] private PlotModel _syntheticRealModel;

    public IList<DataPoint> SyntheticPoints { get; private set; }
    public IList<DataPoint> RealPoints { get; private set; }
    
    public ElectricFieldGraphicsViewModel(/*ISaveService saveService*/)
    {
        //_saveService = saveService;
        _saveService = new PngSaveService();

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

        MockInit();
    }

    [RelayCommand] private void SyntheticToPng() => _saveService.Save(SyntheticModel, _mockFileName);

    private void MockInit()
    {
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

        SyntheticModel.Series.Add(syntheticSeries);
        RealModel.Series.Add(realSeries);
 
        SyntheticRealModel.Series.Add(syntheticSeriesCopy);
        SyntheticRealModel.Series.Add(realSeriesCopy);
    }
}