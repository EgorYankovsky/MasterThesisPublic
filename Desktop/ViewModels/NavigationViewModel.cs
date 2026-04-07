using CommunityToolkit.Mvvm.ComponentModel;
using Desktop.Core.Interfaces;

namespace Desktop.ViewModels;

public partial class NavigationViewModel : ObservableObject
{
    [ObservableProperty] private object? _currentView;

    private readonly INavigationService _navigationService;

    public NavigationViewModel(INavigationService navigationService, IServiceProvider serviceProvider)
    {
        _navigationService = navigationService;
        _navigationService.OnNavigate = vm => CurrentView = vm;

        navigationService.NavigateTo<InputViewModel>();
    }
}