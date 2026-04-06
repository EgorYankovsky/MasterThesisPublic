using Desktop.Core;
using OxyPlot;
using OxyPlot.Axes;
using OxyPlot.Series;

namespace Desktop.ViewModels.FieldViewModels;

public class ORZFieldViewModel : ObservableObject
{
    private PlotModel _plotModel;

    public PlotModel PlotModel
    {
        get => _plotModel;
        set
        {
            _plotModel = value;
            OnPropertyChanged();
        }
    }

    public ORZFieldViewModel()
    {
        _plotModel = new PlotModel {Title = "Heat"};
        _plotModel.Axes.Add(new LinearColorAxis { Palette = OxyPalettes.Rainbow(100)});

        var singleData = new double[100];
        for (int x = 0; x < 100; ++x)
        {
            singleData[x] = Math.Exp(-0.5 * Math.Pow(((double)x - 50.0) / 20.0, 2.0));
        }

        // generate 2d normal distribution
        var data = new double[100, 100];
        for (int x = 0; x < 100; ++x)
        {
            for (int y = 0; y < 100; ++y)
            {
                data[y, x] = singleData[x] * singleData[(y + 30) % 100] * 100;
            }
        }

        var heatMapSeries = new HeatMapSeries
        {
            X0 = 0,
            X1 = 99,
            Y0 = 0,
            Y1 = 99,
            Interpolate = true,
            RenderMethod = HeatMapRenderMethod.Bitmap,
            Data = data
        };
        _plotModel.Series.Add(heatMapSeries);
    }
}