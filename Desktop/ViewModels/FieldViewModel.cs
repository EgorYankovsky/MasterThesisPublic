using System.Collections.ObjectModel;
using System.Windows.Input;
using Desktop.Core;
using Desktop.ViewModels.FieldViewModels;

namespace Desktop.ViewModels;

public class FieldViewModel : ObservableObject
{
    public ICommand ORZFieldViewCommand { get; set; }
    public ICommand OXYFieldViewCommand { get; set; }

    public ORZFieldViewModel ORZFieldViewModel;
    
    public OXYFieldViewModel OXYFieldViewModel;

    private object _currentView;

    public object CurrentView
    {
        get => _currentView;
        private set
        {
            _currentView = value;
            OnPropertyChanged();
        }
    }

    public FieldViewModel()
    {
        ORZFieldViewModel = new();
        OXYFieldViewModel = new();

        _currentView = ORZFieldViewModel;

        ORZFieldViewCommand = new RelayCommand(o => {CurrentView = ORZFieldViewModel; });
        OXYFieldViewCommand = new RelayCommand(o => {CurrentView = OXYFieldViewModel; });
    }
}