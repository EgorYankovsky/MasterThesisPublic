using System.IO;
using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;

namespace Desktop.Core.Shaders;

public class DynamicShader : IDisposable, IShader
{
    public readonly int Handle;

    private readonly Dictionary<string, int> _uniformLocations;

    private readonly int _vertexShader;

    private readonly int _fragmentShader;
        
    private bool disposedValue = false;

    private float _time = 0.0F;

    private int? _vertexArrayObject;
    private int? _vertexBufferObject;

    public DynamicShader(string vertexPath, string fragmentPath)
    {
        // Read shaders.
        string vertexShaderSource = File.ReadAllText(vertexPath);
        string fragmentShaderSource = File.ReadAllText(fragmentPath);
        
        // Bind vertex shader and GLSL code.
        _vertexShader = GL.CreateShader(ShaderType.VertexShader);
        GL.ShaderSource(_vertexShader, vertexShaderSource);
        _fragmentShader = GL.CreateShader(ShaderType.FragmentShader);
        GL.ShaderSource(_fragmentShader, fragmentShaderSource);

        Compile();

        Handle = GL.CreateProgram();

        GL.AttachShader(Handle, _vertexShader);
        GL.AttachShader(Handle, _fragmentShader);

        GL.LinkProgram(Handle);

        GL.GetProgram(Handle, GetProgramParameterName.LinkStatus, out int success);
        if (success == 0)
        {
            string infoLog = GL.GetProgramInfoLog(Handle);
            Console.WriteLine(infoLog);
        }
        
        // Detach shaders, because they've binded.
        GL.DetachShader(Handle, _vertexShader);
        GL.DetachShader(Handle, _fragmentShader);
        GL.DeleteShader(_fragmentShader);
        GL.DeleteShader(_vertexShader);

        // Get all uniform variables in shader.
        GL.GetProgram(Handle, GetProgramParameterName.ActiveUniforms, out var numberOfUniforms);
        _uniformLocations = [];

        for (int i = 0; i < numberOfUniforms; ++i)
        {
            var key = GL.GetActiveUniform(Handle, i, out _, out _);
            var location = GL.GetUniformLocation(Handle, key);
            _uniformLocations.Add(key, location);
        }
    }

    public bool Compile()
    {
        GL.CompileShader(_vertexShader);
        GL.GetShader(_vertexShader, ShaderParameter.CompileStatus, out int successV);
        if (successV == 0)
        {
            string info = GL.GetShaderInfoLog(_vertexShader);
            Console.WriteLine(info);
        }

        GL.CompileShader(_fragmentShader);

        GL.GetShader(_fragmentShader, ShaderParameter.CompileStatus, out int successF);
        if (successF == 0)
        {
            string infoLog = GL.GetShaderInfoLog(_fragmentShader);
            Console.WriteLine(infoLog);
        }
        return successF * successV == 1;
    }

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
    public void Use()
    {
        GL.UseProgram(Handle);
        _time += 5e-2f;
        float green = 0.5F * MathF.Sin(_time) + 0.5F;
        float s = 0.5f * MathF.Sqrt(2);
        //float v = 0.5F * MathF.Cos(_time) + 0.5F;
        float red = MathF.Max(MathF.Sin(0.75f * _time), MathF.Max(MathF.Cos(0.75f * _time), s));

        int vertexColorLocation = GL.GetUniformLocation(Handle, "u_time");
        GL.Uniform1(vertexColorLocation, red);
        //GL.BindVertexArray()

    }

    public void Use(int vao, int vbo)
    {
        GL.UseProgram(Handle);
        _time += 5e-2f;
        float green = 0.5F * MathF.Sin(_time) + 0.5F;
        float s = 0.5f * MathF.Sqrt(2);
        //float v = 0.5F * MathF.Cos(_time) + 0.5F;
        float red = MathF.Max(MathF.Sin(0.75f * _time), MathF.Max(MathF.Cos(0.75f * _time), s));

        int vertexColorLocation = GL.GetUniformLocation(Handle, "u_time");
        GL.Uniform1(vertexColorLocation, red);
        GL.BindVertexArray(vao);

    }

    public int GetAttribLocation(string attribName) => GL.GetAttribLocation(Handle, attribName);


    public void SetInt(string name, int data)
    {
        GL.UseProgram(Handle);
        GL.Uniform1(_uniformLocations[name], data);
    }

    public void SetFloat(string name, float data)
    {
        GL.UseProgram(Handle);
        GL.Uniform1(_uniformLocations[name], data);
    }

    public void SetMatrix4(string name, Matrix4 data)
    {
        GL.UseProgram(Handle);
        GL.UniformMatrix4(_uniformLocations[name], true, ref data);
    }

    public void SetVector3(string name, Vector3 data)
    {
        GL.UseProgram(Handle);
        GL.Uniform3(_uniformLocations[name], data);
    }

    protected virtual void Dispose(bool disposing)
    {
        if (!disposedValue)
        {
            GL.DeleteProgram(Handle);
            disposedValue = true;
        }
    }

    public void Dispose()
    {
        Dispose(true);
        GC.SuppressFinalize(this);
    }

    int IShader.Handle() => Handle;

    ~DynamicShader()
    {
         if (disposedValue == false)
        {
            Console.WriteLine("GPU Resource leak! Did you forget to call Dispose()?");
        }
    }
}