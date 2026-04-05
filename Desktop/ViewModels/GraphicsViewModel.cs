using System.Collections.ObjectModel;
using Desktop.Core;
using Desktop.ViewModels.GraphicsViewModels;

namespace Desktop.ViewModels;

public class GraphicsViewModel : ObservableObject
{
    public RelayCommand ElectricFieldViewCommand { get; set; }
    public RelayCommand EMFViewCommand { get; set; }
    public RelayCommand MagneticFluxViewCommand { get; set; }

    public ElectricFieldGraphicsViewModel ElectricFieldGraphicsViewModel;
    public EMFGraphicsViewModel EMFGraphicsViewModel;
    public MagneticFluxGraphicsViewModel MagneticFluxGraphicsViewModel;

    private object? _currentView;

    public object? CurrentView
    {
        get => _currentView;
        set
        {
            _currentView = value;
            OnPropertyChanged();
        }
    }

    public GraphicsViewModel()
    {
        ElectricFieldGraphicsViewModel = new();
        EMFGraphicsViewModel = new();
        MagneticFluxGraphicsViewModel = new();

        _currentView = ElectricFieldGraphicsViewModel;

        ElectricFieldViewCommand = new RelayCommand(o => { CurrentView = ElectricFieldGraphicsViewModel; });
        EMFViewCommand = new RelayCommand(o => { CurrentView = EMFGraphicsViewModel; });
        MagneticFluxViewCommand = new RelayCommand(o => { CurrentView = MagneticFluxGraphicsViewModel; });

    }
}