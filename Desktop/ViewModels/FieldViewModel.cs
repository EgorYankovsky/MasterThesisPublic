using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Desktop.ViewModels.FieldViewModels;

namespace Desktop.ViewModels;

public partial class FieldViewModel : ObservableObject
{
    public ORZFieldViewModel ORZFieldViewModel;
    
    public OXYFieldViewModel OXYFieldViewModel;

    [ObservableProperty] private object _currentView;

    public FieldViewModel()
    {
        ORZFieldViewModel = new();
        OXYFieldViewModel = new();
        _currentView = ORZFieldViewModel;
    }

    [RelayCommand] private void ToORZFieldView() => CurrentView = ORZFieldViewModel;
    [RelayCommand] private void ToOXYFieldView() => CurrentView = OXYFieldViewModel;
}