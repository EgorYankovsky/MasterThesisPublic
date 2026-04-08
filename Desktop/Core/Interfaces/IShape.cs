namespace Desktop.Core.Interfaces;

public interface IShape
{
    void BindShader(Shader shader);
    void UseShader();
    void Render();
    void Ready();
}