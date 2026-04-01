using System.Configuration;
using System.Data;
using System.Windows;
using System.Text.RegularExpressions;
using System.Windows.Input;

namespace Desktop;

/// <summary>
/// Interaction logic for App.xaml
/// </summary>
public partial class App : Application
{
    private static readonly Regex _regex = new(@"^-?\d*(\.\d*)?$");

    public App()
    {
        
    }

    private void NumberOnly_PreviewTextInput(object sender, TextCompositionEventArgs e)
    {
        e.Handled = !_regex.IsMatch(e.Text);
    }
}

