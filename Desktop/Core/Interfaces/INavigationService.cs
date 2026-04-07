namespace Desktop.Core.Interfaces;

public interface INavigationService
{
    void NavigateTo<TViewModel>() where TViewModel : class;
    Action<object>? OnNavigate { get; set; }
}