using OpenTK.Graphics.OpenGL;
//using OpenTK.Graphics.OpenGL4;
using OpenTK.Windowing.Common;
using OpenTK.Wpf;
using OpenTK.Windowing.Desktop;
using OpenTK.Windowing.GraphicsLibraryFramework;
using System.Windows.Controls;
using Desktop.Core.Interfaces;
using Desktop.ViewModels;
using System.Windows;
using System.Windows.Input;
using System.Media;

namespace Desktop.Views;

public partial class AnomalyView : UserControl
{

    private AnomalyViewModel _anomalyViewModel;

    public AnomalyView(/*AnomalyViewModel anomalyViewModel*/)
    {
        InitializeComponent();
        
        //_anomalyViewModel = anomalyViewModel;
        _anomalyViewModel = new AnomalyViewModel();
        var settings = new GLWpfControlSettings
        {
            MajorVersion = 3,
            MinorVersion = 3,
            RenderContinuously = true,
        };

        myOpenGlControl.Start(settings);
        myOpenGlControl.Focus();

        myOpenGlControl.Unloaded += MyOpenGlControl_OnUnloaded;
        myOpenGlControl.KeyDown += MyOpenGLControl_OnKeyDown;
        myOpenGlControl.KeyUp += MyOpenGLControl_OnKeyUp;
        myOpenGlControl.GotFocus += OnFocus;
        //myOpenGlControl.
    }

    private void MyOpenGlControl_OnReady() => _anomalyViewModel.RenderService.OnReady();    
    private void MyOpenGlControl_OnRender(TimeSpan delta) => _anomalyViewModel.RenderService.OnRender(delta);
    private void MyOpenGlControl_OnUnloaded(object sender, RoutedEventArgs e) => _anomalyViewModel.RenderService.OnUnload();
    private void MyOpenGLControl_OnKeyDown(object sender, KeyEventArgs args) => _anomalyViewModel.RenderService.OnKeyDown(sender, args);
    private void MyOpenGLControl_OnKeyUp(object sender, KeyEventArgs args) => _anomalyViewModel.RenderService.OnKeyUp(sender, args);

    private void OnFocus(object sender, RoutedEventArgs e)
    {
        Console.Beep(5000, 1000);
    }
}