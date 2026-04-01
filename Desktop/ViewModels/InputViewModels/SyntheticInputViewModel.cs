using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Runtime.CompilerServices;
using System.Windows.Input;
using Desktop.Core;

namespace Desktop.ViewModels.InputViewModels;

public class SyntheticInputViewModel : INotifyPropertyChanged
{

    private const int _minPoints = 2;
    private const int _maxPoints = 10;

    public ObservableCollection<string> PointsR { get; set; }
    public ObservableCollection<string> DelimetersAboveR { get; set; }
    public ObservableCollection<string> PointsZ { get; set; }
    public ObservableCollection<string> DelimetersAboveZ { get; set; }

    public ICommand AddPointRCommand { get; }
    public ICommand PopPointRCommand { get; }
    public ICommand AddPointZCommand { get; }
    public ICommand PopPointZCommand { get; }

    public ICommand AddDelimetersRCommand { get; }
    public ICommand PopDelimetersRCommand { get; }
    public ICommand AddDelimetersZCommand { get; }
    public ICommand PopDelimetersZCommand { get; }

    public event PropertyChangedEventHandler? PropertyChanged;

    protected void OnPropertyChanged([CallerMemberName] string? name = null) =>
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));

    public SyntheticInputViewModel()
    {
        PointsR = ["", ""];
        PointsZ = ["", ""];
        AddPointRCommand = new RelayCommand(o => { if (PointsR.Count < _maxPoints) PointsR.Add("");});
        PopPointRCommand = new RelayCommand(o => { if (PointsR.Count > _minPoints) PointsR.RemoveAt(PointsR.Count - 1);});
        AddPointZCommand = new RelayCommand(o => { if (PointsZ.Count < _maxPoints) PointsZ.Add("");});
        PopPointZCommand = new RelayCommand(o => { if (PointsZ.Count > _minPoints) PointsZ.RemoveAt(PointsZ.Count - 1);});
    }
}