using System.IO;
using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;

namespace Desktop.Core.Shaders;

public class DynamicShader(string vertexPath, string fragmentPath) : GLSLShader(vertexPath, fragmentPath), IDisposable
{
    private float _time = 0.0F;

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
        _time += 5e-2f;
        float green = 0.5F * MathF.Sin(_time) + 0.5F;
        float s = 0.5f * MathF.Sqrt(2);
        //float v = 0.5F * MathF.Cos(_time) + 0.5F;
        float red = MathF.Max(MathF.Sin(0.75f * _time), MathF.Max(MathF.Cos(0.75f * _time), s));

        int vertexColorLocation = GL.GetUniformLocation(handle, "u_time");
        GL.Uniform1(vertexColorLocation, red);
        //GL.BindVertexArray()

    }

    public override void Use(int vao, int vbo)
    {
        GL.UseProgram(handle);
        _time += 5e-2f;
        float green = 0.5F * MathF.Sin(_time) + 0.5F;
        float s = 0.5f * MathF.Sqrt(2);
        //float v = 0.5F * MathF.Cos(_time) + 0.5F;
        float red = MathF.Max(MathF.Sin(0.75f * _time), MathF.Max(MathF.Cos(0.75f * _time), s));

        int vertexColorLocation = GL.GetUniformLocation(handle, "u_time");
        GL.Uniform1(vertexColorLocation, red);
        GL.BindVertexArray(vao);

    }

    ~DynamicShader()
    {
        if (disposedValue == false)
        {
            Console.WriteLine("GPU Resource leak! Did you forget to call Dispose()?");
        }
    }
}