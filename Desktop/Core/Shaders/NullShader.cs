namespace Desktop.Core.Shaders;

public class NullShader : GLSLShader
{
    [Obsolete]
    public override void Use()
    {
        throw new NotImplementedException();
    }

    public override void Use(int vao, int vbo) { }

    ~NullShader()
    {
        if (disposedValue == false)
        {
            Console.WriteLine("GPU Resource leak! Did you forget to call Dispose()?");
        }
    }
}