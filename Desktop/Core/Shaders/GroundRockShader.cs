using System.IO;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shaders;

public class GroundRockShader(float[] color) : GLSLShader(_vertPath, _fragPath), IDisposable
{
    private readonly float[] _color = color;

    private static readonly string _basePath = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "..", "..", "..");
    private static readonly string _vertPath = Path.Combine(_basePath, "Core", "Shaders", "static", "groundRockShader.vert");
    private static readonly string _fragPath = Path.Combine(_basePath, "Core", "Shaders", "static", "groundRockShader.frag");
    
    [Obsolete]
    public override void Use()
    {
        throw new NotImplementedException();
    }

    public override void Use(int vao, int vbo)
    {
        GL.UseProgram(handle);
        int vertexColorLocation = GL.GetUniformLocation(handle, "aCol");
        GL.Uniform3(vertexColorLocation, _color[0], _color[1], _color[2]);
        GL.BindVertexArray(vao);
    }

    ~GroundRockShader()
    {
        if (disposedValue == false)
        {
            Console.WriteLine("GPU GroundRock Resource leak! Did you forget to call Dispose()?");
        }
    }
}