using Desktop.Core.Interfaces;

namespace Desktop.Core.Shapes;

public class NullShape(IShader shader) : Shape(shader)
{
    public override uint[] GetIndexes()
    {
        throw new NotImplementedException();
    }

    public override float[] GetVertices()
    {
        throw new NotImplementedException();
    }
}