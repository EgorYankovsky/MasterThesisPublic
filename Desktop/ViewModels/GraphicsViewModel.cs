using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Desktop.Core.Services;
using Desktop.ViewModels.GraphicsViewModels;

namespace Desktop.ViewModels;

public partial class GraphicsViewModel : ObservableObject
{
    public ElectricFieldGraphicsViewModel ElectricFieldGraphicsViewModel;
    public EMFGraphicsViewModel EMFGraphicsViewModel;
    public MagneticFluxGraphicsViewModel MagneticFluxGraphicsViewModel;

    [ObservableProperty] private object _currentView;

    public GraphicsViewModel()
    {
        //ElectricFieldGraphicsViewModel = new(new PngSaveService()); // Very bad, but mock.
        ElectricFieldGraphicsViewModel = new(); // Very bad, but mock.
        EMFGraphicsViewModel = new();
        MagneticFluxGraphicsViewModel = new();
        _currentView = ElectricFieldGraphicsViewModel;
    }

    [RelayCommand] private void ToElectricFieldView() => CurrentView = ElectricFieldGraphicsViewModel;
    [RelayCommand] private void ToEMFView() => CurrentView = EMFGraphicsViewModel;
    [RelayCommand] private void ToMagneticFluxView() => CurrentView = MagneticFluxGraphicsViewModel;

}