using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Interfaces;

public interface IShape
{
    PrimitiveType GetPrimitiveType();
    float[] GetVertices();
}