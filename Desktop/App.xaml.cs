using System.Data;
using System.Windows;
using System.Text.RegularExpressions;
using System.Windows.Input;
using Microsoft.Extensions.DependencyInjection;
using Desktop.Core.Interfaces;
using System.Reflection;
using Desktop.Core.Services;
using Desktop.Views;

namespace Desktop;

/// <summary>
/// Interaction logic for App.xaml
/// </summary>
public partial class App : Application
{
    private static readonly Regex _regex = new(@"^-?\d*(\.\d*)?$");

    public static IServiceProvider? ServiceProvider { get; private set; }

    protected override void OnStartup(StartupEventArgs e)
    {
        base.OnStartup(e);

        var services = new ServiceCollection();
        ConfigureServices(services);
        ServiceProvider = services.BuildServiceProvider();

        

        var mainWindow = ServiceProvider.GetRequiredService<MainWindow>();
        mainWindow.Show();
    }

    private static void ConfigureServices(IServiceCollection services)
    {
        // Register services.
        services.AddSingleton<IRenderService, OpenGLRenderingService>();    //??
        //services.AddSingleton<INavigationService, NavigationService>();
        services.AddSingleton<ISaveService, PngSaveService>();
        services.AddSingleton<IStartSolutionService, StartSolutionService>();

        // Register VM's.
        var VMtypes = Assembly.GetExecutingAssembly()
                              .GetTypes()
                              .Where(t => t.IsClass && !t.IsAbstract && t.Name.EndsWith("ViewModel"));
        foreach (var vm in VMtypes)
        {
            services.AddTransient(vm);
        }        

        // Register opening window.
        services.AddSingleton<MainWindow>();
    }

    public App()
    {
        
    }

    private void NumberOnly_PreviewTextInput(object sender, TextCompositionEventArgs e)
    {
        e.Handled = !_regex.IsMatch(e.Text);
    }
}

