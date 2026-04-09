namespace Desktop.Core.Interfaces;

public interface IShape
{
    void BindShader(IShader shader);
    void UseShader();
    void UseShader(int vao, int vbo);
    void Render();
    void Ready();
    int ShaderHandler();
    float[] GetVertices();
    uint[] GetIndexes();
}