using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Interfaces;

public interface IPrimitive
{
    PrimitiveType GetPrimitiveType();
    float[] GetVertices();
    uint[] GetIndexes();
}