using System.Windows.Input;

namespace Desktop.Core.Interfaces;

public interface IRenderService
{
    void OnReady();
    void OnRender(TimeSpan delta);
    void OnUnload();
    void OnKeyDown(object sender, KeyEventArgs args);
    void OnKeyUp(object sender, KeyEventArgs args);
    void OnMouseEnter(object sender, MouseEventArgs args);
    void OnMouseLeave(object sender, MouseEventArgs args);
}