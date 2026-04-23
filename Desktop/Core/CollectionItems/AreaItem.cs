using System.ComponentModel;
using System.Runtime.CompilerServices;

namespace Desktop.Core.CollectionItems;

public class AreaItem : INotifyPropertyChanged
{
    private string _r0 = string.Empty;
    private string _r1 = string.Empty;
    private string _z0 = string.Empty;
    private string _z1 = string.Empty;

    private string _mu = string.Empty;
    private string _sigma = string.Empty;
    private string _gamma = string.Empty;

    private string R0
    {
        get => _r0;
        set
        {
            _r0 = value;
            OnPropertyChanged();
        }
    }
    
    private string R1
    {
        get => _r1;
        set
        {
            _r1 = value;
            OnPropertyChanged();
        }

    }

    private string Z0
    {
        get => _z0;
        set
        {
            _z0 = value;
            OnPropertyChanged();
        }
    }
    
    private string Z1
    {
        get => _z1;
        set
        {
            _z1 = value;
            OnPropertyChanged();
        }
    }

    private string Mu
    {
        get => _mu;
        set
        {
            _mu = value;
            OnPropertyChanged();
        }

    }

    private string Sigma
    {
        get => _sigma;
        set
        {
            _sigma = value;
            OnPropertyChanged();
        }
    }
    
    private string Gamma
    {
        get => _gamma;
        set
        {
            _gamma = value;
            OnPropertyChanged();
        }
    }

    public event PropertyChangedEventHandler? PropertyChanged;
    protected void OnPropertyChanged([CallerMemberName] string? name = null) =>
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));
}