using System.IO;
using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;

namespace Desktop.Core.Shaders;

public class StaticShader(string vertexPath, string fragmentPath) : GLSLShader(vertexPath, fragmentPath), IDisposable
{
    private static void LinkProgram(int program)
    {
        GL.LinkProgram(program);
        GL.GetProgram(program, GetProgramParameterName.LinkStatus, out var code);
        if (code != (int)All.True)
        {
            throw new Exception($"Error occurred whilst linking Program({program})");
        }
    }

    [Obsolete("Use with vao, vbo instead.")]
    public override void Use()
    {
        GL.UseProgram(handle);
    }

    public override void Use(int vao, int vbo)
    {
        GL.UseProgram(handle);
        GL.BindVertexArray(vao);
    }

    ~StaticShader()
    {
         if (disposedValue == false)
        {
            Console.WriteLine("GPU Resource leak! Did you forget to call Dispose()?");
        }
    }
}