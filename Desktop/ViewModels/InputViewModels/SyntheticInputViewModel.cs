using System.Collections.ObjectModel;
using System.Windows;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Desktop.Core.CollectionItems;

namespace Desktop.ViewModels.InputViewModels;

public partial class SyntheticInputViewModel : ObservableObject
{

    private const int _minPoints = 2;
    private const int _minAreas = 1;
    private const int _maxPoints = 7;
    private const int _maxAreas = 6;

    public ObservableCollection<PointItem> PointsR { get; set; } = [new PointItem(),
                                                                    new PointItem()];
    public ObservableCollection<DelimetersItem> DelimetersAboveR { get; set; } = [new DelimetersItem()];
    public ObservableCollection<PointItem> PointsZ { get; set; } = [new PointItem(),
                                                                    new PointItem()];
    public ObservableCollection<DelimetersItem> DelimetersAboveZ { get; set; } = [new DelimetersItem()];

    public ObservableCollection<AreaItem> Areas { get; set; } = [new AreaItem()];


    private double _areasHeight = 60.0;

    public GridLength AreasHeight
    {
        get => new(_areasHeight);
        set
        {
            _areasHeight = value.Value;
            OnPropertyChanged();
        }
    }

    public SyntheticInputViewModel()
    {
    }

    [RelayCommand]
    private void AddPointR()
    {
        if (PointsR.Count < _maxPoints)
        { 
            PointsR.Add(new PointItem());
            DelimetersAboveR.Add(new DelimetersItem());
        }
    }

    [RelayCommand]
    private void PopPointR()
    {
        if (PointsR.Count > _minPoints)
        {
            PointsR.RemoveAt(PointsR.Count - 1);
            DelimetersAboveR.RemoveAt(DelimetersAboveR.Count - 1);
        }
    }
    
    [RelayCommand]
    private void AddPointZ()
    {
        if (PointsZ.Count < _maxPoints) 
        {
            PointsZ.Add(new PointItem());
            DelimetersAboveZ.Add(new DelimetersItem());
        }  
    }
    
    [RelayCommand]
    private void PopPointZ()
    {
        if (PointsZ.Count > _minPoints) 
        {
            PointsZ.RemoveAt(PointsZ.Count - 1);
            DelimetersAboveZ.RemoveAt(DelimetersAboveZ.Count - 1);
        }
    }

    [RelayCommand]
    private void AddArea()
    {
        if (Areas.Count < _maxAreas) 
        {
            Areas.Add(new AreaItem());
            AreasHeight = new GridLength(10.0 + Areas.Count * 50.0);
        }
    }

    [RelayCommand]
    private void PopArea()
    {
        if (Areas.Count > _minAreas) 
        {
            AreasHeight = new(AreasHeight.Value - 50.0);
            Areas.RemoveAt(Areas.Count - 1);
            //_areasHeight -= Areas.Count * 50;
        }
    }
}