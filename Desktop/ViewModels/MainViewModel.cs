using Desktop.Core;
using Desktop.Views;

namespace Desktop.ViewModels;

public class MainViewModel : ObservableObject
{

    public RelayCommand AnomalyViewCommand { get; set; }
    
    public RelayCommand EmptyViewCommand { get; set; }
    
    public RelayCommand InputViewCommand { get; set; }

    public RelayCommand GraphicsViewCommand { get; set; }

    public RelayCommand FieldViewCommand { get; set; }


    public AnomalyViewModel AnomalyVM { get; set; }

    public EmptyViewModel EmptyVM { get; set; }

    public FieldViewModel FieldVM { get; set; }

    public GraphicsViewModel GraphicsVM { get; set; }

    public InputViewModel InputVM { get; set; }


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
        AnomalyVM = new AnomalyViewModel();
        EmptyVM = new EmptyViewModel();
        FieldVM = new FieldViewModel();
        GraphicsVM = new GraphicsViewModel();
        InputVM = new InputViewModel();

        _currentView = InputVM;

        AnomalyViewCommand = new RelayCommand(o =>
        {
            CurrentView = AnomalyVM;
        });

        EmptyViewCommand = new RelayCommand(o =>
        {
            CurrentView = EmptyVM;
        });

        FieldViewCommand = new RelayCommand(o =>
        {
            CurrentView = FieldVM;
        });

        GraphicsViewCommand = new RelayCommand(o =>
        {
            CurrentView = GraphicsVM;
        });

        InputViewCommand = new RelayCommand(o =>
        {
            CurrentView = InputVM;
        });
    }
}