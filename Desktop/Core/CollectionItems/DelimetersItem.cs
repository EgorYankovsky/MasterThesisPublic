using System.ComponentModel;
using System.Runtime.CompilerServices;

namespace Desktop.Core.CollectionItems;

public class DelimetersItem : INotifyPropertyChanged
{
    public event PropertyChangedEventHandler? PropertyChanged;

    protected void OnPropertyChanged([CallerMemberName] string? name = null) =>
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));

    private string _delims = string.Empty;

    private string _coeffs = string.Empty;

    public string Delims
    {
        get => _delims;
        set
        {
            _delims = value;
            OnPropertyChanged();
        }
    }

    public string Coeffs
    {
        get => _coeffs;
        set
        {
            _coeffs = value;
            OnPropertyChanged();
        }
    }
}