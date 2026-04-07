using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Desktop.Core.Services;

namespace Desktop.ViewModels;


public partial class MainViewModel : ObservableObject
{
    public AnomalyViewModel AnomalyVM { get; set; }

    public FieldViewModel FieldVM { get; set; }

    public GraphicsViewModel GraphicsVM { get; set; }

    public InputViewModel InputVM { get; set; }

    [ObservableProperty] private object _currentView;

    public MainViewModel()
    {
        //AnomalyVM = new AnomalyViewModel(new OpenGLRenderingService());
        AnomalyVM = new AnomalyViewModel();
        FieldVM = new FieldViewModel();
        GraphicsVM = new GraphicsViewModel();
        InputVM = new InputViewModel();

        _currentView = InputVM;
    }

    [RelayCommand] public void ToInputView() => CurrentView = FieldVM;
    [RelayCommand] public void ToAnomalyView() => CurrentView = AnomalyVM; 
    [RelayCommand] public void ToGraphicsView() =>  CurrentView = GraphicsVM;
    [RelayCommand] public void ToFieldView() => CurrentView = FieldVM;
}