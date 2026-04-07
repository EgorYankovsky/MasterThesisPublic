namespace Desktop.Core.Interfaces;

public interface IRenderService
{
    void OnReady();
    void OnRender(TimeSpan delta);

    void OnUnload();
}