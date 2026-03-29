using Desktop.Core;
using Desktop.Views;

namespace Desktop.ViewModels;

public class MainViewModel : ObservableObject
{

    public RelayCommand InputViewCommand { get; set; }
    
    public RelayCommand EmptyViewCommand { get; set; }

    public InputViewModel InputVM { get; set; }

    public EmptyViewModel EmptyVM { get; set; }

    private object _currentView;
    public object CurrentView
    {
        get => _currentView;
        set
        {
            _currentView = value;
            OnPropertyChanged();
        }
    }

    public MainViewModel()
    {
        InputVM = new InputViewModel();
        EmptyVM = new EmptyViewModel();
        _currentView = InputVM;

        InputViewCommand = new RelayCommand(o =>
        {
            CurrentView = InputVM;
        });

        EmptyViewCommand = new RelayCommand(o =>
        {
            CurrentView = EmptyVM;
        });
    }
}