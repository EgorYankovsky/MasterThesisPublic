using Desktop.Core.Interfaces;

namespace Desktop.Core.Shapes;

public class InductionSource : IShape
{
    public void BindShader(IShader shader)
    {
        throw new NotImplementedException();
    }

    public List<uint> GetIndexes()
    {
        throw new NotImplementedException();
    }

    public List<float> GetVertices()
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

    public int ShaderHandler()
    {
        throw new NotImplementedException();
    }

    public void Unload()
    {
        throw new NotImplementedException();
    }

    public void UseShader()
    {
        throw new NotImplementedException();
    }

    public void UseShader(int vao, int vbo)
    {
        throw new NotImplementedException();
    }

    uint[] IShape.GetIndexes()
    {
        throw new NotImplementedException();
    }

    float[] IShape.GetVertices()
    {
        throw new NotImplementedException();
    }
}