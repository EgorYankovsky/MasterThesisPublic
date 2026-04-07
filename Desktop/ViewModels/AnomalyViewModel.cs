using Desktop.Core.Interfaces;
using CommunityToolkit.Mvvm.ComponentModel;
using Desktop.Core.Services;

namespace Desktop.ViewModels;

public class AnomalyViewModel(/*IRenderService renderService*/) : ObservableObject
{
    private readonly IRenderService _renderService = new GPUOpenGLRenderingService();
    //private readonly IRenderService _renderService = new OpenGLRenderingService();
    //private readonly IRenderService _renderService = renderService;

    public IRenderService RenderService => _renderService;
}