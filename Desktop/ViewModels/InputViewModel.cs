using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Desktop.Core;
using Desktop.Core.Interfaces;
using Desktop.ViewModels.InputViewModels;

namespace Desktop.ViewModels;

public partial class InputViewModel : ObservableObject
{
    //private readonly INavigationService _navigationService;

    public SyntheticInputViewModel SyntheticInputViewModel { get; set; }
    public InitialInputViewModel InitialInputViewModel { get; set; }

    [ObservableProperty] private object _currentView;

    public InputViewModel()
    {
        SyntheticInputViewModel = new SyntheticInputViewModel();
        InitialInputViewModel = new InitialInputViewModel();
        _currentView = SyntheticInputViewModel;
    }

    [RelayCommand] private void ToSytheticView() => CurrentView = SyntheticInputViewModel;
    [RelayCommand] private void ToInitialView() => CurrentView = InitialInputViewModel;
}