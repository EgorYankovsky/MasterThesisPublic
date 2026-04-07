using Desktop.Core.Interfaces;
using OxyPlot;
using OxyPlot.Wpf;

namespace Desktop.Core.Services;

public class PngSaveService : ISaveService
{
    public bool Save(PlotModel plotModel, string path)
    {
        /*
        string fileName = "C:\\Users\\USER\\Desktop\\TestWPF\\TestPhoto.png";
        var pngExporter = new PngExporter { Width = 600, Height = 400 };
        pngExporter.ExportToFile(_syntheticModel, fileName);
        */
        var pngExporter = new PngExporter { Width = 600, Height = 400 };
        try
        {
            pngExporter.ExportToFile(plotModel, path);
            return true;
        }
        catch
        {
            // Better with logger.
            Console.WriteLine($"Failed to write into {path}");
        }
        return false;
    }
}