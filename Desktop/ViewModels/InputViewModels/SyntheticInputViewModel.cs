using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Runtime.CompilerServices;
using System.Windows;
using System.Windows.Input;
using Desktop.Core;
using Desktop.Core.CollectionItems;

namespace Desktop.ViewModels.InputViewModels;

public class SyntheticInputViewModel : INotifyPropertyChanged
{

    private const int _minPoints = 2;
    private const int _minAreas = 1;
    private const int _maxPoints = 10;
    private const int _maxAreas = 6;

    public ObservableCollection<PointItem> PointsR { get; set; } = [new PointItem(),
                                                                    new PointItem()];
    public ObservableCollection<DelimetersItem> DelimetersAboveR { get; set; } = [new DelimetersItem()];
    public ObservableCollection<PointItem> PointsZ { get; set; } = [new PointItem(),
                                                                    new PointItem()];
    public ObservableCollection<DelimetersItem> DelimetersAboveZ { get; set; } = [new DelimetersItem()];

    public ObservableCollection<AreaItem> Areas { get; set; } = [new AreaItem()];


    private double _areasHeight = 360.0;

    public GridLength AreasHeight
    {
        get => new(_areasHeight);
        set
        {
            _areasHeight = value.Value;
            OnPropertyChanged();
        }
    }

    public ICommand AddPointRCommand { get; }
    public ICommand PopPointRCommand { get; }
    public ICommand AddPointZCommand { get; }
    public ICommand PopPointZCommand { get; }

    public ICommand AddAreaCommand { get; }
    public ICommand PopAreaCommand { get; }

    public event PropertyChangedEventHandler? PropertyChanged;

    protected void OnPropertyChanged([CallerMemberName] string? name = null)
    {
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));
    }

    public SyntheticInputViewModel()
    {
        AddPointRCommand = new RelayCommand
        (
            o => 
            { 
                if (PointsR.Count < _maxPoints)
                { 
                    PointsR.Add(new PointItem());
                    DelimetersAboveR.Add(new DelimetersItem());
                }
            }
        );
        
        PopPointRCommand = new RelayCommand
        (
            o => 
            { 
                if (PointsR.Count > _minPoints)
                {
                    PointsR.RemoveAt(PointsR.Count - 1);
                    DelimetersAboveR.RemoveAt(DelimetersAboveR.Count - 1);
                }
            }
        );

        AddPointZCommand = new RelayCommand
        (
            o => 
            { 
                if (PointsZ.Count < _maxPoints) 
                {
                    PointsZ.Add(new PointItem());
                    DelimetersAboveZ.Add(new DelimetersItem());
                }   
            }
        );

        PopPointZCommand = new RelayCommand
        (
            o => 
            { 
                if (PointsZ.Count > _minPoints) 
                {
                    PointsZ.RemoveAt(PointsZ.Count - 1);
                    DelimetersAboveZ.RemoveAt(DelimetersAboveZ.Count - 1);
                }
            }
        );

        AddAreaCommand = new RelayCommand
        (
            o => 
            { 
                if (Areas.Count < _maxAreas) 
                {
                    Areas.Add(new AreaItem());
                    AreasHeight = new GridLength(10.0 + Areas.Count * 50.0);
                }
            }
        );

        PopAreaCommand = new RelayCommand
        (
            o => 
            { 
                if (Areas.Count > _minAreas) 
                {
                    AreasHeight = new(AreasHeight.Value - 50.0);
                    Areas.RemoveAt(Areas.Count - 1);
                    //_areasHeight -= Areas.Count * 50;
                }
            }
        );
    }
}