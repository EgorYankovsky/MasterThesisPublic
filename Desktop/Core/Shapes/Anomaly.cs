using Desktop.Core.Interfaces;

namespace Desktop.Core.Shapes;

public class Anomaly : IShape
{

    private IShader _shader;

    public uint[] GetIndexes()
    {
        throw new NotImplementedException();
    }
    public int ShaderHandler() => _shader.Handle();


    public float[] GetVertices()
    {
        throw new NotImplementedException();
    }

    public void Ready()
    {
        throw new NotImplementedException();
    }

    public void Render()
    {
        throw new NotImplementedException();
    }

    public void UseShader()
    {
        throw new NotImplementedException();
    }

    public void BindShader(IShader shader)
    {
        throw new NotImplementedException();
    }

    public void UseShader(int vao, int vbo)
    {
        throw new NotImplementedException();
    }

    public void Unload()
    {
        throw new NotImplementedException();
    }
}