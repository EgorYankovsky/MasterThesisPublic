using Desktop.Core;
using Desktop.ViewModels.InputViewModels;

namespace Desktop.ViewModels;

public class InputViewModel : ObservableObject
{
    public RelayCommand SyntheticViewCommand { get; set; }
    public RelayCommand InitialViewCommand { get; set; }

    public SyntheticInputViewModel SyntheticInputViewModel { get; set; }
    public InitialInputViewModel InitialInputViewModel { get; set; }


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

    public InputViewModel()
    {
        SyntheticInputViewModel = new SyntheticInputViewModel();
        InitialInputViewModel = new InitialInputViewModel();

        SyntheticViewCommand = new RelayCommand(o => {CurrentView = SyntheticInputViewModel;});
        InitialViewCommand = new RelayCommand(o => {CurrentView = InitialInputViewModel;});

        _currentView = SyntheticInputViewModel;
    }
}