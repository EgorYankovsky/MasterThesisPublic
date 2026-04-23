using OxyPlot;

namespace Desktop.Core.Interfaces;

public interface ISaveService
{
    bool Save(PlotModel plotModel, string path);
}